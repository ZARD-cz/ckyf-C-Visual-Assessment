// 我方三个单位的类声明
#ifndef ROBOT_H_
#define ROBOT_H_

#include "unit.h"

namespace abyss {

class Hero : public Unit{
    public:
    Hero(std::string id, std::string name, int hp, int atk,int armor);
    ~Hero();
    bool IsHero() const override;
    int Power() const override;
    void OnTurn(BattleContext& ctx) override;
    protected:
    int armor_;
};
class Warrior: public Hero{
    public:
    Warrior();
    int TakeDamage(int damage) override;
};
class Shield: public Hero{
    public:
    Shield();
    int TakeDamage(int damage) override;
};
class Cleric: public Hero{
    public:
    Cleric();
};     

}  // namespace abyss

#endif  // ROBOT_H_
