#include "Observers.h"

void HudObserver::onScoreChanged(const ScoreChanged& ev) { lastScore = ev.newScore; }
int HudObserver::getLastScore() const { return lastScore; }

void AchievementObserver::checkAchievement(int topPoints, const ScoreChanged& ev, const std::string& name) {
    if (ev.oldScore < topPoints && ev.newScore >= topPoints) unlocked.push_back(name);
}
void AchievementObserver::onScoreChanged(const ScoreChanged& ev) {
    checkAchievement(100, ev, "First Blood");
    checkAchievement(500, ev, "Veteran");
    checkAchievement(1000, ev, "Legend");
}
const std::vector<std::string>& AchievementObserver::getUnlocked() const { return unlocked; }

void LoggerObserver::onScoreChanged(const ScoreChanged& ev) { history.push_back(ev); }
const std::vector<ScoreChanged>& LoggerObserver::getHistory() const { return history; }

void SoundObserver::onScoreChanged(const ScoreChanged& ev) {
    if (ev.newScore - ev.oldScore >= 50) shouldPlay = true;
}
bool SoundObserver::consumeShouldPlay() {
    bool cur = shouldPlay;
    shouldPlay = false;
    return cur;
}
