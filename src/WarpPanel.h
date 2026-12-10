#pragma once

#include <string_view>

namespace WarpPanel {

inline constexpr double SecondsPerMinute = 60;

struct Options {
    double duration{};
    bool visible{};
};

enum class Access { Waiting, Host, Guest };
enum class Outcome { None, Complete, Stopped };
enum class StartResult { Started, Unavailable, Busy, Paused };

struct Snapshot {
    Access access{};
    bool active{}, paused{}, saving{}, limited{};
    int peers{};
    double target{}, advanced{}, elapsed{};
    Outcome lastOutcome{};
    double lastAdvanced{}, lastElapsed{};
};

struct Controls {
    Snapshot (*status)();
    StartResult (*start)(const Options& options);
    void (*stop)();
    double (*parseMinutes)(std::wstring_view input);
};

void Update(const Controls& controls, double now, bool screenActive);
void Shutdown();
}
