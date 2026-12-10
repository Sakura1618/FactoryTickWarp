#include "Native.h"
#include "WarpPanel.h"
#include "FactoryModPanelClient.h"
#include <algorithm>
#include <iterator>
#include <string>

namespace WarpPanel {
namespace {

constexpr char Mod[] = "FactoryTickWarp";
constexpr char Page[] = "control";
constexpr double SecondsPerHour = 60 * SecondsPerMinute;
enum class Notice { None, Duration, Busy, Paused, Unavailable };

const FmpApi* api{};
const Controls* controls{};
double nextConnect{}, nextRefresh{};
bool blocked{}, continuous{};
Access lastAccess{};
bool lastActive{};
Outcome lastOutcome{};
Options settings{10 * SecondsPerMinute, false};
std::wstring durationText = L"10";
Notice notice{};

void Block(bool value) {
    if (api && value != blocked && api->set_blocked(Mod, value) == FMP_OK) blocked = value;
}

const wchar_t* NoticeText() {
    switch (notice) {
    case Notice::Duration: return L"Enter at least 0.001 factory minutes.";
    case Notice::Busy: return L"A warp is running or finishing.";
    case Notice::Paused: return L"Resume the game before starting a warp.";
    case Notice::Unavailable: return L"Load a game as the host to start a warp.";
    case Notice::None: return nullptr;
    }
    return nullptr;
}

void DrawRun(const FmpClient::Form& form, const Snapshot& state) {
    const auto title = state.paused ? L"Warp paused" : state.saving ? L"Waiting for the save to finish" : L"Warp running";
    wchar_t detail[140]{}, progress[96]{};
    const double minutes = state.advanced / SecondsPerMinute;
    const double rate = state.advanced / std::max(state.elapsed, 0.001);
    swprintf_s(detail, L"%.2f real min elapsed · +%.2f× average", state.elapsed / SecondsPerMinute, rate);
    if (state.target > 0) {
        const double ratio = std::clamp(state.advanced / state.target, 0.0, 1.0);
        swprintf_s(progress, L"%.1f%% · %.3f / %.3f factory min", 100 * ratio, minutes, state.target / SecondsPerMinute);
        form.Progress(title, ratio, progress, detail);
    } else {
        swprintf_s(progress, L"Continuous · %.3f factory min added", minutes);
        form.Text(progress, detail);
    }
    if (state.limited) {
        form.Text(L"Multiplayer speed limit", L"A guest does not have Factory Tick Warp. Extra speed is capped at +1.65×.");
    } else if (state.peers) {
        swprintf_s(progress, L"Guests with Factory Tick Warp connected · %d", state.peers);
        form.Text(progress);
    }
    form.Button("stop", L"Stop the current warp", L"Stop", L"Keeps the factory time already added. F7 also stops the warp.");
}

void Build(void*, const FmpWriter* writer) {
    const FmpClient::Form form(writer);
    const Snapshot state = controls->status();
    if (state.access != Access::Host) {
        form.Text(state.access == Access::Guest ? L"Only the host controls warp" : L"Waiting for a loaded world");
        return;
    }
    if (state.active) {
        DrawRun(form, state);
        return;
    }

    const wchar_t* feedback = NoticeText();
    if (feedback) {
        form.Text(L"Check warp settings", feedback);
    } else if (state.lastOutcome != Outcome::None) {
        wchar_t finished[128]{};
        swprintf_s(finished, L"Added %.3f factory min in %.2f real min",
                   state.lastAdvanced / SecondsPerMinute, state.lastElapsed / SecondsPerMinute);
        form.Text(state.lastOutcome == Outcome::Complete ? L"Last warp complete" : L"Last warp stopped", finished);
    }

    form.Toggle("visible", L"Keep the scene visible", settings.visible,
                L"Turn off to use the fast-forward loading screen.");
    const FmpButton shortcuts[] = {
        {"warp_1h", L"Warp 1 hour", 0},
        {"warp_24h", L"Warp 24 hours", 0},
    };
    if (!form.ButtonRow(L"Quick warp", shortcuts, static_cast<uint32_t>(std::size(shortcuts)))) {
        form.Button(shortcuts[0].id, L"Add 60 factory minutes", shortcuts[0].text);
        form.Button(shortcuts[1].id, L"Add 1,440 factory minutes", shortcuts[1].text);
    }

    const wchar_t* choices[] = {L"Timed", L"Continuous"};
    form.Choice("mode", L"Warp mode", choices, 2, continuous);
    if (!continuous) form.Input("duration", L"Factory minutes to add", durationText.c_str(), 18,
                                L"Use a value of at least 0.001.");
    form.Button("start", L"Advance factory simulation", L"Start warp",
                settings.visible ? L"Progress and Stop appear on this page." : L"The loading screen shows progress. Press F7 to stop.");
}

void StartWarp(double duration) {
    switch (controls->start({duration, settings.visible})) {
    case StartResult::Started:
        notice = Notice::None;
        Block(!settings.visible);
        break;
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
            settings.duration = duration;
            durationText = event->text;
            notice = Notice::None;
        }
    } else if (id == "mode") {
        continuous = event->value != 0;
        notice = Notice::None;
    } else if (id == "visible") {
        settings.visible = event->value != 0;
    } else if (id == "warp_1h") {
        StartWarp(SecondsPerHour);
    } else if (id == "warp_24h") {
        StartWarp(24 * SecondsPerHour);
    } else if (id == "start") {
        if (continuous || notice != Notice::Duration) StartWarp(continuous ? 0 : settings.duration);
    } else if (id == "stop") {
        controls->stop();
    }
}

}

void Update(const Controls& game, double now, bool screenActive) {
    if (!api) {
        if (now < nextConnect) return;
        nextConnect = now + 1;
        const auto* candidate = FmpClient::Find();
        if (!candidate) return;
        const FmpPage page{sizeof(FmpPage), Mod, Page, Mod, L"Factory Tick Warp",
                           L"Warp controls", nullptr, 10, 0, nullptr, Build, Event};
        controls = &game;
        if (candidate->register_page(&page) != FMP_OK) return;
        api = candidate;
    }
    Block(screenActive);
    if (!api->is_open() || now < nextRefresh) return;
    nextRefresh = now + 0.30;
    const Snapshot state = game.status();
    if (state.active || state.active != lastActive || state.access != lastAccess || state.lastOutcome != lastOutcome) {
        api->refresh_page(Mod, Page);
    }
    lastActive = state.active;
    lastAccess = state.access;
    lastOutcome = state.lastOutcome;
}

void Shutdown() {
    if (api && FmpClient::Find() == api) {
        Block(false);
        api->unregister_page(Mod, Page);
    }
    api = nullptr;
}
}
