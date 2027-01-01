#include "robot.h"
#include "report.h"

namespace abyss {
    Hero::Hero(std::string id, std::string name, int hp, int atk,int armor)
        :Unit(id,name,hp,atk),armor_(armor),maxhp_(hp){}
    Hero::~Hero(){}
    bool Hero::IsHero() const{return true;}
    int Hero::Power() const{return atk_; }
    int Hero::TakeDamage(int damage) {
        if(damage-armor_<0)damage=0;
        else damage-=armor_; 
        const int actual = std::min(damage, hp_);
        hp_ -= actual;
        return actual;
    }
     void Hero::OnTurn(BattleContext& ctx){
        (void)ctx;
        auto enemies = ctx.AliveOf(false);
        Unit* target=nullptr;
        for(auto p=enemies.begin();p!=enemies.end();p++){
            if((*p)->Id()=="mage") target= *p;
            else if((*p)->MaxHp()==35) target= *p;
        }
        if(target!=nullptr){
        int dmg = target->TakeDamage(Power());
        Attack(Id(), target->Id(), dmg);
            if (!target->Alive()) {
                Die(target->Id());}}
        if(enemies.size()>0){
        int dmg=enemies[0]->TakeDamage(atk_);
        Attack(Id(),enemies[0]->Id(),dmg);
        if(enemies[0]->Hp()<=0){
        Die(enemies[0]->Id()); 
        }}
    }

    
    Warrior::Warrior():Hero("warrior","卡尔文",150,24,2){}
    
    Shield::Shield():Hero("shield","布莱恩",180,11,4){}
    
    
    Cleric::Cleric():Hero("cleric","艾琳",130,4,0){} 
    void Cleric::OnTurn(BattleContext& ctx){
        (void)ctx;
        auto allies = ctx.AliveOf(true);
        auto yaosile = std::max_element(allies.begin(), allies.end(),
            [](const Unit* a, const Unit* b){ return (a->MaxHp()-a->Hp()) < (b->MaxHp()-b->Hp()); });
        if (yaosile != allies.end() && (*yaosile)->Hp() < (*yaosile)->MaxHp()) {
            (*yaosile)->Heal(15);
        }
    }
}  // namespace abyss
