# EventDrivenScoreSystem

EventDrivenScoreSystem is a modern C++ project that demonstrates the **Observer Pattern** implemented using an **event-driven architecture**, **weak ownership**, and **RAII-based subscriptions**.

The project focuses on clean design, safe lifetime management, and extensibility, following modern C++ (C++20) best practices.

---

## Key Concepts Demonstrated

- Observer Pattern (decoupled subject–observer design)
- Event objects (`ScoreChanged`) instead of primitive parameters
- `std::weak_ptr` to avoid ownership cycles and dangling references
- RAII subscriptions with automatic unsubscription
- Separation of core logic and UI (I/O only in `main.cpp`)
- Clean, testable, and extensible architecture

---

## Architecture Overview

- **GameScore** – Subject that manages score state and notifies observers
- **ScoreObserver** – Observer interface
- **Concrete Observers**:
  - `HudObserver` – tracks last score
  - `AchievementObserver` – unlocks achievements at score thresholds
  - `LoggerObserver` – logs score changes
  - `SoundObserver` – triggers sound events
- **Subscription** – RAII handle that automatically unsubscribes on destruction

---

## Project Structure

EventDrivenScoreSystem/
├── GameScore.h
├── GameScore.cpp
├── ScoreEvent.h
├── ScoreObserver.h
├── Observers.h
├── Observers.cpp
└── main.cpp

yaml
Copiază codul

---

## Build & Run

### Compile (GCC / MinGW, C++20)
```bash
g++ -std=c++20 main.cpp GameScore.cpp Observers.cpp -o main
Run
bash
Copiază codul
./main
Why This Project Matters
This project goes beyond a basic Observer implementation by using:

RAII for safe and automatic subscription management

Weak references to prevent memory leaks

Event-based notifications for future extensibility

It reflects real-world patterns used in game engines and modern C++ frameworks.

Possible Extensions
Unit tests (without I/O)

Thread-safe notifications

Generic event dispatcher

Header-only version

Integration with a real game loop