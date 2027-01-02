#include "enemy.h"
#include "report.h"

namespace abyss {

    Enemy::Enemy(std::string id, std::string name, int hp, int atk):
        Unit(id,name,hp,atk){}
    Enemy::~Enemy() {}
    bool Enemy::IsHero() const{return false;}
    int Enemy::Power()const{return atk_;}
    int Enemy::TakeDamage(int damage) {
        const int actual = std::min(damage, hp_);
        hp_ -= actual;
        return actual;}
    void Enemy::OnTurn(BattleContext& ctx){
        auto heroes= ctx.AliveOf(true);
        if (heroes.empty()) return;
        Unit* target=nullptr;
        for(auto p=heroes.begin();p!=heroes.end();p++){
            if((*p)->Id()=="shield") target= *p; 
        }
        if(target!=nullptr){
        int dmg = target->TakeDamage(Power());
        Attack(Id(), target->Id(), dmg);
            if (!target->Alive()) {
                Die(target->Id());}}
        if(target==nullptr){
            int dmg = heroes[0]->TakeDamage(Power());
            Attack(Id(), heroes[0]->Id(), dmg);
            if (!heroes[0]->Alive()) {
                Die(heroes[0]->Id());
            }
        }
    }

    Gob::Gob(std::string id) : Enemy(id, "哥布林", 55, 16) {}
    Gob::~Gob() {}

    Archer::Archer(std::string id) : Enemy(id, "骷髅弓箭手", 40, 12) {}
    Archer::~Archer(){}

    Mage::Mage():Enemy("mage","深渊法师",130,15){}
    Mage::~Mage(){}
    void Mage::OnTurn(BattleContext& ctx){
        auto heroes= ctx.AliveOf(true);
        if (heroes.empty()) return;
        Unit* target=nullptr;
        for(auto p=heroes.begin();p!=heroes.end();p++){
            if((*p)->Id()=="shield") target= *p; 
        }
        if(target!=nullptr){
        int dmg = target->TakeDamage(Power());
        Attack(Id(), target->Id(), dmg);
            if (!target->Alive()) {
                Die(target->Id());}}
        if(target==nullptr){
            int dmg = heroes[0]->TakeDamage(Power());
            Attack(Id(), heroes[0]->Id(), dmg);
            if (!heroes[0]->Alive()) {
                Die(heroes[0]->Id());
            }
        }
        auto allies = ctx.AliveOf(false);
        auto yaosile = std::max_element(allies.begin(), allies.end(),
            [](const Unit* a, const Unit* b){ return (a->MaxHp()-a->Hp()) < (b->MaxHp()-b->Hp()); });
        if (yaosile != allies.end() && (*yaosile)->Hp() < (*yaosile)->MaxHp()&&(*yaosile)->Id() != "mage") {
            (*yaosile)->Heal(14);
        }
        if((index+1)%3==0&&allies.size()<5){
            ctx.SpawnEnemy("skel"+std::to_string((index+1)/3),"召唤骷髅",35,11);
        }
        index++;
    }

    Sg::Sg(std::string id):Enemy(id,"骨甲卫士",75,18){}
    Sg::~Sg(){}
    int Sg::TakeDamage(int damage){
        const int actual = std::min((damage * 70) / 100, hp_);
        hp_ -= actual;
        return actual;
    }

    Dragon::Dragon():Enemy("dragon","深渊巨龙",360,32){}
    Dragon::~Dragon(){}
    int Dragon::TakeDamage(int damage){
        float resist_;
        switch (statue_){
            case 0: resist_ = r1; break;
            case 1: resist_ = r2; break;
            case 2: resist_ = r3; break;
            default:resist_=0;  break;
        }
        const int actual = std::min(static_cast<int>(damage * (1.0 - resist_)), hp_);
        hp_ -= actual;
        return actual;
    }
    int Dragon::Power()const{ 
        int atk;
        switch (statue_){
            case 0: atk = 22; break;
            case 1: atk = 48; break;
            case 2: atk = 32; break;
            default:atk=0;  break;
        }
        return atk;
    }
    void Dragon::OnTurn(BattleContext& ctx){
        if(hp_<=90&&weak==0){
            weak=1;
        }
        statue_ = (index/4)%3;
        auto heroes= ctx.AliveOf(true);
        if(heroes.empty()) return;
        if(index%4==0&&index!=0){
            auto maxhp_hero = std::max_element(heroes.begin(), heroes.end(),
            [](const Unit* a, const Unit* b){ return a->Hp() < b->Hp(); });
            ctx.Petrify((*maxhp_hero)->Id(),2);
        }
        index++;
        if(weak==1) return;
        Unit* target=nullptr;
        for(auto p=heroes.begin();p!=heroes.end();p++){
            if((*p)->Id()=="shield") target= *p; 
        }
        if(target!=nullptr){
        int dmg = target->TakeDamage(Power());
        Attack(Id(), target->Id(), dmg);
            if (!target->Alive()) {
                Die(target->Id());}}
        if(target==nullptr){
            int dmg = heroes[0]->TakeDamage(Power());
            Attack(Id(), heroes[0]->Id(), dmg);
            if (!heroes[0]->Alive()) {
                Die(heroes[0]->Id());
            }
        }
    }

    Soul::Soul():Enemy("soul","龙灵",90,28){}
    Soul::~Soul(){}
    int Soul::TakeDamage(int damage){
        const int actual = std::min(static_cast<int>(damage * (1.0 - resist_)), hp_);
        hp_ -= actual;
        return actual;
    }
    void Soul::OnTurn(BattleContext& ctx){
        auto enemy= ctx.AliveOf(false);
        Unit* dragon=nullptr;
        for(auto p=enemy.begin();p!=enemy.end();p++){
            if((*p)->Id()=="dragon") dragon=*p;
        }
        
        if(index==0&&dragon!=nullptr&&dragon->Hp()<=90){
            dragon->Heal(360);
        }
        if(index==1) return;
        auto heroes= ctx.AliveOf(true);
        if (heroes.empty()) return;
        for(auto p=heroes.begin();p!=heroes.end();p++){
            int atk = (*p)->TakeDamage(Power());
            Attack(Id(), (*p)->Id(), atk);
            if (!(*p)->Alive()) {
                Die((*p)->Id()); 
        }}
    }
}  // namespace abyss
