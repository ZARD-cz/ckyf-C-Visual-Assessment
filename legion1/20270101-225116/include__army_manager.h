// 军队管理类：所有单位的增删查改
#ifndef ARMY_MANAGER_H_
#define ARMY_MANAGER_H_

#include <memory>
#include <string>
#include <vector>

#include "unit.h"

namespace abyss {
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
