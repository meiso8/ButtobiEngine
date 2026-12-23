#pragma once
#include<chrono>

class TimeManager {

public:
    static float DeltaTime();
    static constexpr float GetConstDeltaTime() { return kDeltaTime_; };
    static float GameTime();
    TimeManager();
    void Update();
    static float GetLocalTimer(const float currentTimer, const float startTime, const float endTime);
private:
   std::chrono::steady_clock::time_point reference_;
    static float deltaTime_;
    static float gameTime_;
    static constexpr float kDeltaTime_ = 1.0f / 60.0f;

};