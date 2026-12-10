#include "MachineGroups.h"
#include "Bindings.h"
#include <MinHook.h>
#include <intrin.h>
#include <algorithm>
#include <array>
#include <numeric>
#include <utility>

namespace MachineGroups {
namespace {
// CL 523335, Win64. UE passes TFunctionRef and TArrayView by address.
struct Body {
    void (*invoke)(void*, int*);
    void* context;
};
struct View { void* data; int count; };
using ParallelFor = void (*)(const wchar_t*, int, int, const Body*, unsigned char, int, const View*);
using WorkerCount = int (*)(int, int, int);
constexpr int Unbalanced = 2; // EParallelForFlags::Unbalanced
constexpr int MaxGroups = 512;
constexpr int SampleEvery = 32;

ParallelFor originalDispatch{};
WorkerCount workerCount{};
const void* machineReturn{};
const void* machineCallback{};
thread_local const void* activeFactory{};

struct Scope {
    const void* previous;
    explicit Scope(const void* factory) : previous(std::exchange(activeFactory, factory)) {}
    ~Scope() { activeFactory = previous; }
};

// Only the game thread changes the plan. Each worker owns its sample slot
// until the native ParallelFor returns and joins every group.
struct alignas(64) Sample {
    double seconds{};
    char padding[64 - sizeof(double)]{}; // Separate the workers' cache lines.
};
struct Plan {
    const void* owner{};
    int count{};
    std::uint64_t passes{};
    std::array<int, MaxGroups> order{};
    std::array<double, MaxGroups> costs{};
    std::array<Sample, MaxGroups> samples{};
} plan;
std::uint64_t scheduledPasses{};

struct MappedWork { const Body* stock; Plan* plan; };

template<bool Measure>
void Invoke(void* context, int* index) {
    const auto& work = *static_cast<const MappedWork*>(context);
    const int slot = work.plan->order[*index];
    int originalIndex = slot;
    if constexpr (Measure) {
        const double start = native::Now();
        work.stock->invoke(work.stock->context, &originalIndex);
        work.plan->samples[slot].seconds = native::Now() - start;
    } else {
        work.stock->invoke(work.stock->context, &originalIndex);
    }
}

void Dispatch(const wchar_t* name, int count, int minBatch, const Body* body,
              unsigned char preWork, int flags, const View* contexts) {
    if (!activeFactory || _ReturnAddress() != machineReturn || !body ||
        reinterpret_cast<const void*>(body->invoke) != machineCallback || !body->context ||
        native::Read<const void*>(body->context, sizeof(void*)) != activeFactory ||
        count < 2 || count > MaxGroups || minBatch != 1 || flags != Unbalanced ||
        !contexts || contexts->count || workerCount(count, minBatch, flags) < 2) {
        originalDispatch(name, count, minBatch, body, preWork, flags, contexts);
        return;
    }

    if (plan.owner != activeFactory || plan.count != count) {
        plan.owner = activeFactory;
        plan.count = count;
        plan.passes = 0;
        std::iota(plan.order.begin(), plan.order.begin() + count, 0);
        std::fill_n(plan.costs.begin(), count, 0.);
    }
    const bool measure = plan.passes < 3 || plan.passes % SampleEvery == 0;
    ++plan.passes;
    ++scheduledPasses;
    Scope nested(nullptr);
    MappedWork work{body, &plan};
    const Body mapped{measure ? &Invoke<true> : &Invoke<false>, &work};
    originalDispatch(name, count, minBatch, &mapped, preWork, flags, contexts);
    if (!measure) return;

    for (int index = 0; index < count; ++index) {
        double& cost = plan.costs[index];
        const double sample = plan.samples[index].seconds;
        cost = cost ? 0.75 * cost + 0.25 * sample : sample;
    }
    std::sort(plan.order.begin(), plan.order.begin() + count, [](int a, int b) {
        return plan.costs[a] == plan.costs[b] ? a < b : plan.costs[a] > plan.costs[b];
    });
}
} // namespace

bool Install(HMODULE factoryGame) {
    originalDispatch = nullptr;
    auto* target = native::Address<unsigned char*>(factoryGame, ABI::FactoryParallelFor);
    // A different detour may already own this entry in the loaded game.
    constexpr unsigned char entry[]{0x85, 0xd2, 0x0f, 0x84, 0xdb, 0x04, 0x00, 0x00};
    if (std::memcmp(target, entry, sizeof(entry)) != 0) return false;
    machineReturn = native::Address<const void*>(factoryGame, ABI::MachineDispatchReturn);
    machineCallback = native::Address<const void*>(factoryGame, ABI::MachineGroupBody);
    workerCount = native::Address<WorkerCount>(factoryGame, ABI::ParallelWorkerCount);
    return MH_CreateHook(target, reinterpret_cast<void*>(&Dispatch),
                         reinterpret_cast<void**>(&originalDispatch)) == MH_OK;
}

void BeginRun() { plan.owner = nullptr; scheduledPasses = 0; }
std::uint64_t ScheduledPasses() { return scheduledPasses; }

void Tick(FactoryTick original, void* factory, float dt, int type, bool balance) {
    Scope scope(balance && originalDispatch && !activeFactory ? factory : nullptr);
    original(factory, dt, type);
}
} // namespace MachineGroups
