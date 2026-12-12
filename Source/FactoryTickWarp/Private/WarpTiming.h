#pragma once

#include <cmath>
#include <string_view>

namespace WarpTiming {
constexpr float MaxStep = 0.033f;
constexpr double MaxGuestRate = 1.65;
constexpr double MaxGuestCredit = 0.075;

inline double ParseMinutes(std::wstring_view Word) {
    if (Word.empty() || Word.size() > 18) return 0;
    double Minutes = 0, Weight = 0;
    for (wchar_t Character : Word) {
        if (Character == L'.' && Weight == 0) { Weight = 1; continue; }
        if (Character < L'0' || Character > L'9') return 0;
        const int Digit = Character - L'0';
        if (Weight > 0) {
            Weight *= 0.1;
            Minutes += Digit * Weight;
        } else {
            Minutes = Minutes * 10 + Digit;
        }
    }
    return Minutes * 60;
}

struct FStep {
    float Seconds;
    int Substeps;
};

inline bool CanPair(int Peers, float MaxDelta, int MaxSubsteps) {
    return !Peers && MaxDelta > 0 && MaxDelta <= MaxStep && MaxSubsteps >= 2;
}

inline FStep Next(float MaxDelta, bool Pair, double Remaining) {
    const float Step = MaxDelta < MaxStep ? MaxDelta : MaxStep;
    const float Limit = Pair ? 2 * Step : Step;
    const float Dt = Remaining < Limit ? static_cast<float>(Remaining) : Limit;
    return { Dt, Dt > MaxDelta ? 2 : 1 };
}
}
