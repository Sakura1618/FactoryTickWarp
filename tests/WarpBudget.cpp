#include "../src/WarpBudget.h"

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
    assert(!BalanceMachines(0, false));
    assert(!BalanceMachines(0.0001, false));
    assert(BalanceMachines(0.0002, false));
    assert(BalanceMachines(0.001, false));
    assert(!BalanceMachines(0.01, true));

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
                                assert(end >= now + 0.18 && end <= now + 0.48);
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
    std::puts("Warp scheduling checks passed");
}
