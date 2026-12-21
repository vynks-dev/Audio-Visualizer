#pragma once

#include <functional>

using EasingFunc = std::function<double (double, double, double)>;

namespace AmplitudeEasing {
    EasingFunc linearGrowth(float rate);
    EasingFunc linearDecay(float rate);
    EasingFunc exponentialGrowth(float rate);
    EasingFunc exponentialDecay(float rate);
    EasingFunc exponentialGrowthToMax(float rate);
    EasingFunc exponentialDecayToZero(float rate);
    EasingFunc instant();
}