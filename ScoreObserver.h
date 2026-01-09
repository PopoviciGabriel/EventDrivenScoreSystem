#pragma once
#include "ScoreEvent.h"

class ScoreObserver {
public:
    virtual void onScoreChanged(const ScoreChanged& ev) = 0;
    virtual ~ScoreObserver() = default;
};
