#include "army_manager.h"
#include "report.h"

namespace abyss {

    std::vector<class Unit*> ArmyManager::AliveOf(bool hero_side)const{
        std::vector<class Unit*> Result;
        if(hero_side==true){
        for(auto p=Heroes.begin();p!=Heroes.end();p++){
            if((*p)->Alive()){
                Result.push_back(p->get());
            }
        }}
        else{
        for(auto p=Enemies.begin();p!=Enemies.end();p++){
            if((*p)->Alive()){
                Result.push_back(p->get());
            }
        }}
        return Result;
    }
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
