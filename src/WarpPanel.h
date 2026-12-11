#pragma once
#include <cstdint>

#include <string_view>
#include "WarpText.h"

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
    bool active{}, paused{}, gamePaused{}, saving{}, limited{};
    int peers{};
    double target{}, advanced{}, elapsed{};
    Outcome lastOutcome{};
    double lastAdvanced{}, lastElapsed{};
};

struct Controls {
    Snapshot (*status)();
    StartResult (*start)(const Options& options);
    void (*stop)();
    void (*togglePause)();
    void (*setRendering)(bool enabled);
    void (*shortcutChanged)();
    double (*parseMinutes)(std::wstring_view input);
};

const WarpText& CurrentText();
bool CanUseShortcut(uint32_t chord);
void Update(const Controls& controls, double now, bool screenActive);
void Shutdown();
}
