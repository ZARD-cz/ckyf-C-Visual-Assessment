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
#include "battle.h"
namespace abyss {
    class Battle: public BattleContext {
    public:
    explicit Battle(ArmyManager& army):army_(army){}
    ~Battle()override{};
    void SpawnEnemy(const std::string& id, const std::string& name,int hp, int atk)override{
        army_.AddEnemy(std::make_shared<Enemy>(id,name,hp,atk));
    };
    void SpawnEnemyUnit(std::shared_ptr<class Unit> unit)override{
        army_.AddEnemy(std::move(unit));
    };
    std::vector<class Unit*> AliveOf(bool hero_side)override{
        return army_.AliveOf(hero_side);
    };
    void Petrify(const std::string& unit_id, int turns)override{
        (void) turns;
        auto heroes=army_.AliveOf(true);
        for(auto p=heroes.begin();p!=heroes.end();p++){
            if((*p)->Id()==unit_id){
                auto hero=dynamic_cast<Hero*>(*p);
                if(hero!=nullptr){
                    hero->Pertrify();
                }
                break;
            }
        }   
    };
    /*std::vector<class Unit*> PertrifyOf(){
        auto heroes=army_.AliveOf(true);
        std::vector<class Unit*> pertrified;
        for(auto p=heroes.begin();p!=heroes.end();p++){
            if((*p)->PertrifyOf()==1){
                pertrified.push_back(*p);
            }
        }
        return pertrified;
    }*/
    protected:
    ArmyManager& army_;
    };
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
        Battle battle(army);
        while(!army.AliveOf(true).empty()  && !army.AliveOf(false).empty())
        {
        auto heroes=army.AliveOf(true);
        for(auto p=heroes.begin();p!=heroes.end();p++){
            (*p)->OnTurn(battle);
        }
        auto enemy=army.AliveOf(false);
        for(auto p=enemy.begin();p!=enemy.end();p++){
            (*p)->OnTurn(battle);
        }
        }
    };


void Stage2(){
    ArmyManager army;
    SetupStage(2,army);
    Battle battle(army);
    while(!army.AliveOf(true).empty()  && !army.AliveOf(false).empty())
        {
        auto heroes=army.AliveOf(true);
        for(auto p=heroes.begin();p!=heroes.end();p++){
            (*p)->OnTurn(battle);
        }
        auto enemy=army.AliveOf(false);
        for(auto p=enemy.begin();p!=enemy.end();p++){
            (*p)->OnTurn(battle);
        }
        }
};
void Stage3(){
    ArmyManager army;
    SetupStage(3,army);
    Battle battle(army);
    int soul=0;
    while(!army.AliveOf(true).empty()  && !army.AliveOf(false).empty())
        {
        auto heroes=army.AliveOf(true);
        for(auto p=heroes.begin();p!=heroes.end();p++){
            if(soul==1) (*p)->Heal(12);
            (*p)->OnTurn(battle);
        }
        auto enemy=army.AliveOf(false);
        if(!enemy.empty()&&enemy[0]->Hp()<=90&&soul==0){
            battle.SpawnEnemyUnit(std::make_shared<Soul>());
            soul=1;
        }
        for(auto p=enemy.begin();p!=enemy.end();p++){
            (*p)->OnTurn(battle);
        }
        }
};
}  // namespace abyss
