#pragma once
#include "Native.h"

namespace MachineGroups {
using FactoryTick = void (*)(void*, float, int);

bool Install(HMODULE factoryGame);
void BeginRun();
std::uint64_t ScheduledPasses();
void Tick(FactoryTick original, void* factory, float dt, int type, bool balance);
}
