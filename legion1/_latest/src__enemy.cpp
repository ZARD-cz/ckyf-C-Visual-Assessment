#include "enemy.h"

namespace abyss {

    Enemy::Enemy(std::string id, std::string name, int hp, int atk):
        Unit(id,name,hp,atk){}
    Enemy::~Enemy() {}
    bool Enemy::IsHero() const{return false;}
    int Enemy::Power()const{return atk_;}
    void Enemy::OnTurn(BattleContext& ctx) {}
    int Enemy::TakeDamage(int damage) {
        const int actual = std::min(damage, hp_);
        hp_ -= actual;
        return actual;
    }


    Gob::Gob(std::string id) : Enemy(id, "哥布林", 55, 16) {}
    Gob::~Gob() {}

    Archer::Archer(std::string id) : Enemy(id, "骷髅弓箭手", 40, 12) {}
    Archer::~Archer(){}

    Mage::Mage():Enemy("mage","深渊法师",130,15){}
    Mage::~Mage(){}

    Sg::Sg(std::string id):Enemy(id,"骨甲卫士",75,18){}
    Sg::~Sg(){}
    int Sg::TakeDamage(int damage){
        const int actual = std::min(static_cast<int>(damage * (1.0 - resist_)), hp_);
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

    Soul::Soul():Enemy("soul","龙灵",90,28){}
    Soul::~Soul(){}
    int Soul::TakeDamage(int damage){
        const int actual = std::min(static_cast<int>(damage * (1.0 - resist_)), hp_);
        hp_ -= actual;
        return actual;
    }
}  // namespace abyss
