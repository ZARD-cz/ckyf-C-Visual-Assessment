#include "robot.h"

namespace abyss {

Hero::Hero(std::string id, std::string name, int hp, int atk,int armor)
        :Unit(id,name,hp,atk),armor_(armor){}
    Hero::~Hero() {}
    bool Hero::IsHero() const{return true;}
    int Hero::Power() const{return atk_; }
    void Hero::OnTurn(BattleContext& ctx){(void)ctx;}
    
    
    
    Warrior::Warrior():Hero("warrior","卡尔文",150,24,2){}
    int Warrior::TakeDamage(int damage) {
        if(armor_>damage) damage=0;
        else damage -=armor_;
        const int actual = std::min(damage, hp_);
        hp_ -= actual;
        return actual;
    }
    
    
    
    Shield::Shield():Hero("shield","布莱恩",180,11,4){}
    int Shield::TakeDamage(int damage){
        if(armor_>damage) damage=0;
        else damage -=armor_;
        const int actual = std::min(damage, hp_);
        hp_ -= actual;
        return actual;
    }
    
    
    Cleric::Cleric():Hero("cleric","艾琳",130,4,0){} 

}  // namespace abyss
