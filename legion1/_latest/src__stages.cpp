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
void Stage1(){
    StageMark(1,""腐化前哨");
   ArmyManager().AddHero(std::make_shared<Warrior>());
   ArmyManager().AddHero(std::make_shared<Shield>());
   ArmyManager().AddHero(std::make_shared<Cleric>());
   ArmyManager().AddEnemy(std::make_shared<Gob>("gob1"));
   ArmyManager().AddEnemy(std::make_shared<Gob>("gob2"));
   ArmyManager().AddEnemy(std::make_shared<Archer>("a1"));
   ArmyManager().AddEnemy(std::make_shared<Archer>("a2"));
   
};










void Stage2(){};
void Stage3(){};


}  // namespace abyss

