#pragma once
#include <vector>
#include <memory>
#include <cstddef>
#include "ScoreObserver.h"

class GameScore {
private:
    struct Entry {
        std::size_t id;
        std::weak_ptr<ScoreObserver> obs;
    };

    std::vector<Entry> observers;
    std::size_t nextId{1};
    int score{0};

    void notify(const ScoreChanged& ev);

public:
    class Subscription {
        GameScore* owner;
        std::size_t id;

    public:
        Subscription(GameScore* o = nullptr, std::size_t i = 0);
        Subscription(const Subscription&) = delete;
        Subscription& operator=(const Subscription&) = delete;

        Subscription(Subscription&& other) noexcept;
        Subscription& operator=(Subscription&& other) noexcept;

        ~Subscription();
    };

    Subscription subscribe(const std::shared_ptr<ScoreObserver>& obs);
    void unsubscribe(std::size_t idOpt);

    void addScore(int points);
    void resetScore();
    int getScore() const;
};
