#include "WarpTiming.h"
#include "WarpBudget.h"

#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWarpTimingAutomation, "FactoryTickWarp.Timing",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FWarpTimingAutomation::RunTest(const FString&) {
    using namespace WarpTiming;
    TestTrue(TEXT("Solo allowed to pair"), CanPair(0, MaxStep, 2));
    TestFalse(TEXT("Guest uses single steps"), CanPair(1, MaxStep, 2));
    TestFalse(TEXT("Respect substep limit"), CanPair(0, MaxStep, 1));
    TestFalse(TEXT("Respect step ceiling"), CanPair(0, 0.05f, 2));
    TestTrue(TEXT("Solo deadline capped"), WarpBudget::Deadline(1., 1., 0.2, 0.01, false, true, false) <= 1.34);
    TestTrue(TEXT("Networked deadline"), WarpBudget::Deadline(1., 1., 0.01, 0.01, false, true, true) <= 1.03334);
    TestTrue(TEXT("Minimum duration"), FMath::IsNearlyEqual(ParseMinutes(L"0.001"), 0.06, 1.e-9));
    TestEqual(TEXT("Reject invalid duration"), ParseMinutes(L"2e9"), 0.);
    for (const double Target : {0.06, 0.066, 0.072, 0.099, 1.506, 120., 600.}) {
        double Progress = 0.;
        int32 Steps = 0;
        int32 Updates = 0;
        while (Target - Progress > 1.e-6 && Updates < 20000) {
            const auto Step = Next(MaxStep, true, Target - Progress);
            if (Step.Seconds <= 0.f || Step.Seconds > Step.Substeps * MaxStep) {
                AddError(TEXT("Invalid delta")); return false;
            }
            Progress += Step.Seconds;
            Steps += Step.Substeps;
            ++Updates;
        }
        TestTrue(TEXT("Reached target"), FMath::IsNearlyEqual(Target, Progress, 1.e-6));
        TestEqual(TEXT("Native step count"), Steps, FMath::CeilToInt32(Target / 0.033 - 1.e-6));
        TestEqual(TEXT("Native update count"), Updates, (Steps + 1) / 2);
    }
    return true;
}
#endif
