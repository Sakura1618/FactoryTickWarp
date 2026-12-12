#pragma once

struct WarpText {
    const wchar_t* category;
    const wchar_t* controls;
    const wchar_t* settings;
    const wchar_t* waitingForWorld;
    const wchar_t* hostOnly;
    const wchar_t* running;
    const wchar_t* paused;
    const wchar_t* gamePaused;
    const wchar_t* saving;
    const wchar_t* waitingForFactory;
    const wchar_t* completed;
    const wchar_t* stopped;
    const wchar_t* factoryAdded;
    const wchar_t* elapsed;
    const wchar_t* averageSpeed;
    const wchar_t* minute;
    const wchar_t* multiplayerLimit;
    const wchar_t* guests;
    const wchar_t* presets;
    const wchar_t* oneHour;
    const wchar_t* day;
    const wchar_t* mode;
    const wchar_t* timed;
    const wchar_t* continuous;
    const wchar_t* factoryMinutes;
    const wchar_t* durationHint;
    const wchar_t* start;
    const wchar_t* pause;
    const wchar_t* resume;
    const wchar_t* stop;
    const wchar_t* busy;
    const wchar_t* unpauseGame;
    const wchar_t* shortcut;
    const wchar_t* shortcutHint;
    const wchar_t* timedShortcutHint;
    const wchar_t* renderScene;
    const wchar_t* renderWarning;
    const wchar_t* renderPriority;
    const wchar_t* overlayHint;
    const wchar_t* saveFailed;
};

const WarpText& WarpTextForLanguage(const wchar_t* language);
