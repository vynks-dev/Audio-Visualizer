#include <algorithm>

#include "audio/AmplitudeEasing.h"


namespace AmplitudeEasing {

    EasingFunc linearGrowth(float rate) {
        return [rate](double curHeight, double targetHeight, double dt) {
            return std::min(curHeight + rate * dt, targetHeight);
        };
    }


    EasingFunc linearDecay(float rate) {
        return [rate](double curHeight, double targetHeight, double dt) {
            return std::max(curHeight - rate * dt, targetHeight);
        };
    }

    EasingFunc exponentialGrowth(float rate) {
        return [rate](double curHeight, double targetHeight, double dt) {
            return std::min(curHeight + (targetHeight - curHeight) * rate * dt, targetHeight);
        };
    }

    EasingFunc exponentialDecay(float rate) {
        return [rate](double curHeight, double targetHeight, double dt) {
            return std::max(curHeight + (targetHeight - curHeight) * rate * dt, targetHeight);
        };
    }

    EasingFunc exponentialGrowthToMax(float rate) {
        return [rate](double curHeight, double targetHeight, double dt) {
            return std::min(curHeight + (1.0 - curHeight) * rate * dt, targetHeight);
        };
    }

    EasingFunc exponentialDecayToZero(float rate) {
        return [rate](double curHeight, double targetHeight, double dt) {
            return std::max(curHeight * (1.0 - rate * dt), targetHeight);
        };
    }

    EasingFunc instant() {
        return [](double curHeight, double targetHeight, double dt) {
            return targetHeight;
        };
    }
}