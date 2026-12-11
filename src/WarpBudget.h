#pragma once

#include <algorithm>

namespace WarpBudget {

// A sub-millisecond step can still contain a thousand machines.
inline bool BalanceMachines(double stepCost, bool hasPeers) {
    return !hasPeers && stepCost >= 0.00015;
}

// All durations are wall seconds. Normal solo play can run on a listen host.
// UpdatePeers counts pending connections as well as fully joined players.
inline double Deadline(double now, double frameStart, double baseCost, double substepCost,
                       bool visible, bool networked, bool hasPeers) {
    if (!visible && !hasPeers) {
        return now + std::clamp(24 * baseCost, 0.18, 0.48);
    }

    if (!hasPeers) {
        // The loop admits only whole substeps. Round to the nearest step
        // instead of leaving the entire fractional remainder idle every frame.
        const double budget = 1.0 / 20 + std::min(0.005, 0.5 * substepCost);
        return std::max(now + 0.006, std::min(now + budget - std::max(0.003, baseCost), frameStart + budget));
    }

    const double period = networked ? 1.0 / 30 : 1.0 / 20;
    const double slice = period - std::max(0.005, baseCost + 0.002);
    return std::max(now + 0.006, std::min(now + slice, frameStart + period - 0.002));
}

} // namespace WarpBudget
