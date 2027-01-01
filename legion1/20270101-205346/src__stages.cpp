// 三关的敌人配置
//
// 每一关的敌人名单与数值见左侧任务简报的「关卡设计表」。
// 你要自己设计一种数据结构，把三关的配置表达出来。
#include "robot.h"
#include "army_manager.h"
#include "report.h"
#include "stages.h"
#include "unit.h"
#include "enemy.h"
namespace abyss {
    void SetupStage(int index,ArmyManager& army){
        army.AddHero(std::make_shared<Warrior>());
        army.AddHero(std::make_shared<Shield>());
        army.AddHero(std::make_shared<Cleric>());
        switch (index){
            case 1:
                army.AddEnemy(std::make_shared<Gob>("gob1"));
                army.AddEnemy(std::make_shared<Gob>("gob2"));
                army.AddEnemy(std::make_shared<Archer>("a1"));
                army.AddEnemy(std::make_shared<Archer>("a2"));
                army.AddEnemy(std::make_shared<Archer>("a3"));
                break;
            case 2:
            army.AddEnemy(std::make_shared<Mage>());
            army.AddEnemy(std::make_shared<Sg>("sg1"));
            army.AddEnemy(std::make_shared<Sg>("sg2"));
            break;
            case 3:
            army.AddEnemy(std::make_shared<Dragon>());
            default: break;
                }
            }
    void Stage1(){
        ArmyManager army;
        SetupStage(1,army);
    

    
    }










void Stage2(){};
void Stage3(){};


}  // namespace abyss
