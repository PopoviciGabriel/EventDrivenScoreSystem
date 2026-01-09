#include "GameScore.h"
#include <algorithm>

GameScore::Subscription::Subscription(GameScore* o, std::size_t i) : owner(o), id(i) {}

GameScore::Subscription::Subscription(Subscription&& other) noexcept : owner(other.owner), id(other.id) {
    other.owner = nullptr;
}

GameScore::Subscription& GameScore::Subscription::operator=(Subscription&& other) noexcept {
    if (this != &other) {
        if (owner) owner->unsubscribe(id);
        owner = other.owner;
        id = other.id;
        other.owner = nullptr;
    }
    return *this;
}

GameScore::Subscription::~Subscription() {
    if (owner) owner->unsubscribe(id);
}

GameScore::Subscription GameScore::subscribe(const std::shared_ptr<ScoreObserver>& obs) {
    if (!obs) return Subscription{nullptr, 0};

    observers.erase(
        std::remove_if(observers.begin(), observers.end(),
            [](const Entry& e) { return e.obs.expired(); }),
        observers.end()
    );

    for (const Entry& e : observers) {
        if (auto s = e.obs.lock(); s == obs)
            return Subscription{nullptr, 0};
    }

    std::size_t id = nextId++;
    observers.push_back(Entry{id, obs});
    return Subscription{this, id};
}

void GameScore::unsubscribe(std::size_t idOpt) {
    if (idOpt == 0) return;

    observers.erase(
        std::remove_if(observers.begin(), observers.end(),
            [idOpt](const Entry& e) {
                return e.id == idOpt || e.obs.expired();
            }),
        observers.end()
    );
}

void GameScore::addScore(int points) {
    if (points <= 0) return;
    int oldScore = score;
    score += points;
    notify(ScoreChanged{oldScore, score});
}

void GameScore::resetScore() {
    int oldScore = score;
    score = 0;
    notify(ScoreChanged{oldScore, score});
}

int GameScore::getScore() const {
    return score;
}

void GameScore::notify(const ScoreChanged& ev) {
    observers.erase(
        std::remove_if(observers.begin(), observers.end(),
            [&](const Entry& e) {
                if (auto s = e.obs.lock()) {
                    s->onScoreChanged(ev);
                    return false;
                }
                return true;
            }),
        observers.end()
    );
}
