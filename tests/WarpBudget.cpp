#include "../Source/FactoryTickWarp/Private/WarpBudget.h"

#include "../Source/FactoryTickWarp/Private/WarpTiming.h"

#include <cassert>
#include <cmath>
#include <cstdio>

namespace {
// Preserve the old budget whenever a guest is joining or already connected.
double GuestDeadline(double now, double start, double base, bool host) {
    const double period = host ? 1.0 / 30 : 1.0 / 20;
    const double slice = period - std::max(0.005, base + 0.002);
    return std::max(now + 0.006, std::min(now + slice, start + period - 0.002));
}

bool Near(double a, double b) { return std::abs(a - b) < 1e-9; }
}

int main() {
    using namespace WarpBudget;
    constexpr double start = 1000;
    for (bool host : {false, true}) {
        for (bool peers : {false, true}) {
            for (bool visible : {false, true}) {
                for (double spent : {0., 0.007, 0.02, 0.09}) {
                    const double now = start + spent;
                    for (double base : {0., 0.002, 0.006, 0.016, 0.035, 0.3}) {
                        for (double step : {0., 0.0002, 0.003, 0.006, 0.016, 0.07}) {
                            const double end = Deadline(now, start, base, step, visible, host, peers);
                            assert(std::isfinite(end) && end >= now + 0.006);
                            if (peers) {
                                assert(Near(end, GuestDeadline(now, start, base, host)));
                            } else if (visible) {
                                assert(Near(end, Deadline(now, start, base, step, true, false, false)));
                                assert(end <= std::max(now + 0.006, start + 0.055) + 1e-9);
                            } else {
                                assert(end >= now + 0.18 && end <= now + 0.34);
                            }
                        }
                    }
                }
            }
        }
    }

    // With a 21 ms base and 6 ms per step, five steps fit by rounding.
    const double end = Deadline(0.010, 0, 0.021, 0.006, true, false, false);
    assert(0.010 + 5 * 0.006 < end && 0.010 + 6 * 0.006 >= end);
    using namespace WarpTiming;
    for (const int peers : {0, 1, 2}) {
        for (const float delta : {0.016f, MaxStep, 0.05f}) {
            for (const int limit : {1, 2, 4}) {
                const bool pair = CanPair(peers, delta, limit);
                assert(pair == (peers == 0 && limit >= 2 && delta <= MaxStep));
                for (const double target : {0.06, 0.066, 0.072, 0.099, 1.506, 120., 600., 3600.}) {
                    double elapsed = 0;
                    int steps = 0;
                    while (target - elapsed > 1.e-6) {
                        const auto tick = Next(delta, pair, target - elapsed);
                        assert(tick.Seconds > 0 && tick.Substeps <= (pair ? 2 : 1));
                        assert(tick.Seconds / tick.Substeps <= std::min(delta, MaxStep));
                        elapsed += tick.Seconds;
                        steps += tick.Substeps;
                    }
                    assert(std::abs(target - elapsed) < 1.e-6);
                    if (delta == MaxStep && target == 120.) assert(steps == 3637);
                    if (delta == MaxStep && target == 600.) assert(steps == 18182);
                }
            }
        }
    }
    assert(Near(ParseMinutes(L"0.001"), 0.06) && Near(ParseMinutes(L"1440"), 86400.));
    for (auto bad : {L"-1", L"1.2.3", L"0,1", L"1e2", L"NaN", L"1234567890123456789"}) {
        assert(ParseMinutes(bad) == 0.);
    }
    std::puts("Warp scheduling checks passed");
}
