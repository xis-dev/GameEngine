#pragma once
#include "EnemySpawner.h"

class RusherSpawner: public EnemySpawner<Rusher> {

    void spawnOne() override;

};

inline void RusherSpawner::spawnOne() {

}
