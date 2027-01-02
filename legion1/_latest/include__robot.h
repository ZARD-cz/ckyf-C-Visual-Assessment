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
    int TakeDamage(int damage) override;
    void Pertrify();
    protected:
    int index=0;
    int statue_=0;
    int armor_;
    const int maxhp_;
};
class Warrior: public Hero{
    public:
    Warrior();
};
class Shield: public Hero{
    public:
    Shield();
};
class Cleric: public Hero{
    public:
    Cleric();
    void OnTurn(BattleContext& ctx) override;
};     

}  // namespace abyss

#endif  // ROBOT_H_
