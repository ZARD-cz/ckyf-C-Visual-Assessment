// 军队管理类：所有单位的增删查改
#ifndef ARMY_MANAGER_H_
#define ARMY_MANAGER_H_

#include <memory>
#include <string>
#include <vector>

#include "unit.h"

namespace abyss {
    class Battle: public BattleContext{
    public:
        ~Battle();
    void SpawnEnemy(const std::string& id, const std::string& name,int hp, int atk)override;
    void SpawnEnemyUnit(std::shared_ptr<class Unit> unit)override;
    std::vector<class Unit*> AliveOf(bool hero_side)override;
    void Petrify(const std::string& unit_id, int turns)override;
    };


    class ArmyManager {
    public:
        ArmyManager();
        ~ArmyManager();
        void AddHero(std::shared_ptr<Unit> hero);
        void AddEnemy(std::shared_ptr<Unit> enemy);
        std::vector<class Unit*> AliveOf(bool hero_side)const;
    private:
    std::vector<std::shared_ptr<Unit>> Heroes;
    std::vector<std::shared_ptr<Unit>> Enemies;
// 在这里声明你的管理类

    }; // namespace abyss
}
#endif  // ARMY_MANAGER_H_
