#ifndef TIMESYSTEM_H
#define TIMESYSTEM_H

#include "common.h"

class TimeSystem {
private:
    float tickInterval;       // 固定时间步长（秒）
    float accumulatedTime;    // 累计时间
    SpeedLevel currentSpeed;  // 当前速度档位

    void setSpeedByLevel(SpeedLevel level);

public:
    TimeSystem();
    bool shouldUpdate(float deltaTime);  // 基于时间的更新控制
    void setSpeedLevel(SpeedLevel level);
    void updateSpeedByScore(int score);  // 随得分动态加速
    SpeedLevel getCurrentSpeed() const;
    float getTickInterval() const;
};

#endif // TIMESYSTEM_H