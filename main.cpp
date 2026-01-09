#include <iostream>
#include <memory>

#include "GameScore.h"
#include "Observers.h"

int main()
{
    GameScore game;

    auto hud   = std::make_shared<HudObserver>();
    auto ach   = std::make_shared<AchievementObserver>();
    auto log   = std::make_shared<LoggerObserver>();
    auto sound = std::make_shared<SoundObserver>();

    // Permanent subscriptions
    auto subHud = game.subscribe(hud);
    auto subAch = game.subscribe(ach);
    auto subLog = game.subscribe(log);
    // ❌ NU subscribem sound aici (opțiunea A)

    auto printState = [&](const char* label)
    {
        std::cout << "\n=== " << label << " ===\n";
        std::cout << "Game score: " << game.getScore() << "\n";
        std::cout << "HUD lastScore: " << hud->getLastScore() << "\n";

        std::cout << "Unlocked achievements (" << ach->getUnlocked().size() << "): ";
        for (const auto& name : ach->getUnlocked())
            std::cout << name << " | ";
        std::cout << "\n";

        const auto& history = log->getHistory();
        std::cout << "Log history size: " << history.size() << "\n";
        if (!history.empty()) {
            const auto& last = history.back();
            std::cout << "Last log: " << last.oldScore
                      << " -> " << last.newScore << "\n";
        }
    };

    game.addScore(50);
    printState("After +50");

    game.addScore(60);
    printState("After +60 (First Blood)");

    game.addScore(400);
    printState("After +400 (Veteran)");

    // Destroy HUD -> weak_ptr expires, auto-cleanup
    hud.reset();
    game.addScore(500);

    std::cout << "\n(HUD destroyed)\n";
    std::cout << "Score: " << game.getScore() << "\n";

    // ---- RAII Sound subscription demo ----
    {
        auto tempSoundSub = game.subscribe(sound);

        game.addScore(50);
        std::cout << "\n[Sound subscribed temporarily]\n";
        std::cout << "Sound should play? "
                  << (sound->consumeShouldPlay() ? "YES" : "NO") << "\n";
    } // tempSoundSub destroyed -> auto-unsubscribe

    game.addScore(50);
    std::cout << "\n[Sound subscription ended]\n";
    std::cout << "Sound should play? "
              << (sound->consumeShouldPlay() ? "YES" : "NO") << "\n";

    game.resetScore();
    std::cout << "\nAfter resetScore(): " << game.getScore() << "\n";

    return 0;
}
