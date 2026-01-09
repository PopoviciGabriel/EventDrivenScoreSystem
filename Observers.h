#pragma once
#include <vector>
#include <string>
#include "ScoreObserver.h"

class HudObserver : public ScoreObserver {
    int lastScore{0};
public:
    void onScoreChanged(const ScoreChanged& ev) override;
    int getLastScore() const;
};

class AchievementObserver : public ScoreObserver {
    std::vector<std::string> unlocked;
    void checkAchievement(int topPoints, const ScoreChanged& ev, const std::string& name);
public:
    void onScoreChanged(const ScoreChanged& ev) override;
    const std::vector<std::string>& getUnlocked() const;
};

class LoggerObserver : public ScoreObserver {
    std::vector<ScoreChanged> history;
public:
    void onScoreChanged(const ScoreChanged& ev) override;
    const std::vector<ScoreChanged>& getHistory() const;
};

class SoundObserver : public ScoreObserver {
    bool shouldPlay{false};
public:
    void onScoreChanged(const ScoreChanged& ev) override;
    bool consumeShouldPlay();
};
