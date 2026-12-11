#include "Native.h"
#include "WarpPanel.h"
#include "WarpSettings.h"
#include "FactoryModPanelClient.h"
#include <algorithm>
#include <iterator>
#include <string>
#include <vector>

namespace WarpPanel {
namespace {

constexpr char Mod[] = "FactoryTickWarp";
constexpr char ControlPage[] = "control";
constexpr double SecondsPerHour = 60 * SecondsPerMinute;
enum class Notice { None, Duration, Busy, Paused, Unavailable };

const FmpApi* api{};
const Controls* controls{};
double nextConnect{}, nextRefresh{};
bool blocked{}, settingsSaveFailed{};
bool continuous = true;
Access lastAccess{};
bool lastActive{};
Outcome lastOutcome{};
double lastAdded{}, lastElapsed{};
double durationSeconds = 10 * SecondsPerMinute;
std::wstring durationText = L"10";
Notice notice{};

void Block(bool value) {
    if (api && value != blocked && api->set_blocked(Mod, value) == FMP_OK) blocked = value;
}

const wchar_t* NoticeText(const WarpText& t) {
    switch (notice) {
    case Notice::Duration: return t.durationHint;
    case Notice::Busy: return t.busy;
    case Notice::Paused: return t.unpauseGame;
    case Notice::Unavailable: return t.waitingForWorld;
    case Notice::None: return nullptr;
    }
    return nullptr;
}

void DrawRun(const FmpClient::Form& form, const Snapshot& state, const WarpText& t) {
    const auto* title = state.paused ? t.paused : state.gamePaused ? t.gamePaused : state.saving ? t.saving : t.running;
    form.Section(title);

    wchar_t amount[128]{}, percent[32]{}, elapsed[96]{}, speed[96]{};
    const double minutes = state.advanced / SecondsPerMinute;
    const double rate = state.advanced / std::max(state.elapsed, 0.001);
    if (state.target > 0) {
        const double ratio = std::clamp(state.advanced / state.target, 0.0, 1.0);
        swprintf_s(amount, L"%.3f / %.3f %ls", minutes, state.target / SecondsPerMinute, t.minute);
        swprintf_s(percent, L"%.1f%%", 100 * ratio);
        form.Progress(t.factoryAdded, ratio, percent, amount);
    } else {
        swprintf_s(amount, L"%.3f %ls", minutes, t.minute);
        form.Text(t.factoryAdded, amount);
    }

    swprintf_s(elapsed, L"%.2f %ls", state.elapsed / SecondsPerMinute, t.minute);
    swprintf_s(speed, L"+%.2f×", rate);
    const auto elapsedRow = FmpClient::Controls::Text(t.elapsed, elapsed);
    const auto speedRow = FmpClient::Controls::Text(t.averageSpeed, speed);
    if (form.Pair(elapsedRow, speedRow) != FMP_OK) {
        form.Add(elapsedRow);
        form.Add(speedRow);
    }

    const auto* key = WarpSettings::Get().shortcutLabel.c_str();
    wchar_t shortcut[96]{};
    if (state.target > 0) {
        swprintf_s(shortcut, L"%ls · %ls", key, t.stop);
        form.Button("stop", t.timed, t.stop, shortcut);
    } else {
        const auto* action = state.paused ? t.resume : t.pause;
        swprintf_s(shortcut, L"%ls · %ls", key, action);
        const FmpButton buttons[] = {{"pause", action, 0}, {"stop", t.stop, 0}};
        if (!form.ButtonRow(t.continuous, buttons, static_cast<uint32_t>(std::size(buttons)), shortcut)) {
            form.Button("pause", t.continuous, action, shortcut);
            form.Button("stop", t.controls, t.stop);
        }
    }

    if (state.limited) {
        form.Text(t.multiplayerLimit);
    } else if (state.peers) {
        wchar_t guests[128]{};
        swprintf_s(guests, L"%ls · %d", t.guests, state.peers);
        form.Text(guests);
    }
}

void DrawLaunch(const FmpClient::Form& form, const WarpText& t) {
    const FmpButton shortcuts[] = {
        {"warp_1h", t.oneHour, 0},
        {"warp_24h", t.day, 0},
    };
    if (!form.ButtonRow(t.presets, shortcuts, static_cast<uint32_t>(std::size(shortcuts)))) {
        for (const auto& preset : shortcuts) form.Button(preset.id, preset.text, t.start);
    }

    const wchar_t* choices[] = {t.timed, t.continuous};
    if (form.Segmented("mode", t.mode, choices, 2, continuous) != FMP_OK) {
        form.Choice("mode", t.mode, choices, 2, continuous);
    }
    if (continuous) {
        form.Button("start", t.continuous, t.start);
    } else {
        form.Input("duration", t.factoryMinutes, durationText.c_str(), 18, t.durationHint);
        const auto* key = WarpSettings::Get().shortcutLabel.c_str();
        wchar_t shortcut[128]{};
        swprintf_s(shortcut, L"%ls · %ls", key, t.timedShortcutHint);
        form.Button("start", t.timed, t.start, shortcut, notice == Notice::Duration);
    }

    if (const auto* feedback = NoticeText(t)) form.Text(feedback);
}

void DrawSettings(const FmpClient::Form& form, const WarpText& t) {
    const auto& settings = WarpSettings::Get();
    form.Section(t.settings);
    form.Toggle("visible", t.renderScene, settings.renderScene);
    form.Text(t.renderWarning, t.renderPriority);
    if (form.Keybind("shortcut", t.shortcut, settings.shortcut, t.shortcutHint) != FMP_OK) {
        std::vector<const wchar_t*> options(std::begin(WarpSettings::ShortcutKeys), std::end(WarpSettings::ShortcutKeys));
        const bool preset = settings.shortcut >= VK_F1 && settings.shortcut <= VK_F12;
        const int selected = preset ? static_cast<int>(settings.shortcut) - VK_F1 : static_cast<int>(options.size());
        if (!preset) options.push_back(settings.shortcutLabel.c_str());
        form.Choice("shortcut", t.shortcut, options.data(), static_cast<uint32_t>(options.size()), selected, t.shortcutHint);
    }
    if (settingsSaveFailed) form.Text(t.saveFailed);
}

void Build(void*, const FmpWriter* writer) {
    const FmpClient::Form form(writer);
    const auto& t = WarpTextForLanguage(writer->language);
    const Snapshot state = controls->status();
    if (state.access != Access::Host) {
        form.Text(state.access == Access::Guest ? t.hostOnly : t.waitingForWorld);
    } else if (state.active) {
        DrawRun(form, state, t);
    } else {
        DrawLaunch(form, t);
    }
    DrawSettings(form, t);

    if (state.access == Access::Host && !state.active && notice == Notice::None && state.lastOutcome != Outcome::None) {
        wchar_t finished[180]{};
        swprintf_s(finished, L"+%.3f %ls  ·  %ls %.2f %ls", state.lastAdvanced / SecondsPerMinute, t.minute,
                   t.elapsed, state.lastElapsed / SecondsPerMinute, t.minute);
        form.Text(state.lastOutcome == Outcome::Complete ? t.completed : t.stopped, finished);
    }
}

void StartWarp(double duration) {
    switch (controls->start({duration, WarpSettings::Get().renderScene})) {
    case StartResult::Started: notice = Notice::None; break;
    case StartResult::Unavailable: notice = Notice::Unavailable; break;
    case StartResult::Busy: notice = Notice::Busy; break;
    case StartResult::Paused: notice = Notice::Paused; break;
    }
}

void Event(void*, const FmpEvent* event) {
    const std::string_view id(event->row_id);
    if (id == "duration") {
        const double duration = controls->parseMinutes(event->text ? event->text : L"");
        if (duration < 0.001 * SecondsPerMinute) {
            notice = Notice::Duration;
        } else {
            durationSeconds = duration;
            durationText = event->text;
            notice = Notice::None;
        }
    } else if (id == "mode") {
        continuous = event->value != 0;
        notice = Notice::None;
    } else if (id == "warp_1h") {
        StartWarp(SecondsPerHour);
    } else if (id == "warp_24h") {
        StartWarp(24 * SecondsPerHour);
    } else if (id == "start") {
        if (continuous || notice != Notice::Duration) StartWarp(continuous ? 0 : durationSeconds);
    } else if (id == "pause") {
        controls->togglePause();
    } else if (id == "stop") {
        controls->stop();
    } else if (id == "visible") {
        const bool enabled = event->value != 0;
        settingsSaveFailed = !WarpSettings::SetRendering(enabled);
        if (!settingsSaveFailed) controls->setRendering(enabled);
    } else if (id == "shortcut") {
        const auto value = static_cast<uint32_t>(event->value);
        if (event->type == FMP_CHOICE && value >= std::size(WarpSettings::ShortcutKeys)) return;
        settingsSaveFailed = !WarpSettings::SetShortcut(event->type == FMP_CHOICE ? VK_F1 + value : value);
        if (!settingsSaveFailed) controls->shortcutChanged();
    }
}

}

const WarpText& CurrentText() {
    return WarpTextForLanguage(api ? api->language() : nullptr);
}

bool CanUseShortcut(uint32_t chord) {
    if (!api) return false;
    if (api->version >= FMP_API_V4 && api->size >= sizeof(FmpApi)) return api->can_use_shortcut(chord) != 0;
    return !api->is_open();
}

void Update(const Controls& game, double now, bool screenActive) {
    if (!api) {
        if (now < nextConnect) return;
        nextConnect = now + 1;
        const auto* candidate = FmpClient::Find();
        if (!candidate) return;
        controls = &game;
        const auto& t = WarpTextForLanguage(candidate->language());
        const FmpPage page{sizeof(FmpPage), Mod, ControlPage, Mod, t.category, t.controls, nullptr,
                           10, 0, nullptr, Build, Event};
        if (candidate->register_page(&page) != FMP_OK) return;
        api = candidate;
    }
    Block(screenActive);
    if (!api->is_open() || now < nextRefresh) return;
    nextRefresh = now + 0.30;
    const Snapshot state = game.status();
    if (state.active || state.active != lastActive || state.access != lastAccess ||
        state.lastOutcome != lastOutcome || state.lastAdvanced != lastAdded || state.lastElapsed != lastElapsed) {
        api->refresh_page(Mod, ControlPage);
    }
    lastActive = state.active;
    lastAccess = state.access;
    lastOutcome = state.lastOutcome;
    lastAdded = state.lastAdvanced;
    lastElapsed = state.lastElapsed;
}

void Shutdown() {
    if (api && FmpClient::Find() == api) {
        Block(false);
        api->unregister_page(Mod, ControlPage);
    }
    api = nullptr;
}
}
