#include "TimeSystem.h"

TimeSystem::TimeSystem() : accumulatedTime(0.0f), currentSpeed(SpeedLevel::MEDIUM) {
    setSpeedByLevel(currentSpeed);  // 初始中等速度
}

void TimeSystem::setSpeedByLevel(SpeedLevel level) {
    // 3档速度配置（SFML 3.0.2时间单位为秒）
    switch (level) {
        case SpeedLevel::LOW:
            tickInterval = 0.2f;  // 5FPS
            break;
        case SpeedLevel::MEDIUM:
            tickInterval = 0.1f;  // 10FPS
            break;
        case SpeedLevel::HIGH:
            tickInterval = 0.05f; // 20FPS
            break;
        default:
            tickInterval = 0.1f;
            break;
    }
}

bool TimeSystem::shouldUpdate(float deltaTime) {
    accumulatedTime += deltaTime;
    if (accumulatedTime >= tickInterval) {
        accumulatedTime -= tickInterval;  // 减去时间步长，避免累计误差
        return true;
    }
    return false;
}

void TimeSystem::setSpeedLevel(SpeedLevel level) {
    currentSpeed = level;
    setSpeedByLevel(level);
}

void TimeSystem::updateSpeedByScore(int score) {
    // 随得分动态加速：每100分提升一档，最高HIGH
    if (score >= 200) {
        setSpeedLevel(SpeedLevel::HIGH);
    } else if (score >= 100) {
        setSpeedLevel(SpeedLevel::MEDIUM);
    } else {
        setSpeedLevel(SpeedLevel::LOW);
    }
}

SpeedLevel TimeSystem::getCurrentSpeed() const {
    return currentSpeed;
}

float TimeSystem::getTickInterval() const {
    return tickInterval;
}