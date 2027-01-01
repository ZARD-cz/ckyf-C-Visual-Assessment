#include "army_manager.h"
#include "report.h"

namespace abyss {

    ArmyManager::ArmyManager() {}
    ArmyManager::~ArmyManager() {}
    void ArmyManager::AddHero(std::shared_ptr<Unit> hero) {
        hero->Announce();
        Heroes.push_back(std::move(hero));
        
    }
    void ArmyManager::AddEnemy(std::shared_ptr<Unit> enemy) {
        enemy->Announce();
        Enemies.push_back(std::move(enemy));
        
    }
    
    
// 在这里实现管理类

}  // namespace abyss
