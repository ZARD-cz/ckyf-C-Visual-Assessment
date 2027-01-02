// 所有敌方单位的类声明
#ifndef ENEMY_H_
#define ENEMY_H_

#include "unit.h"

namespace abyss {

class Enemy : public Unit{
    public:
    Enemy(std::string id, std::string name, int hp, int atk);
    ~Enemy() override;
    bool IsHero() const override;
    int Power()const override;
    void OnTurn(BattleContext& ctx) override;
    int TakeDamage(int damage) override;
};


class Gob:public Enemy{
    public:
    Gob(std::string id);
    ~Gob();
};
class Archer:public Enemy{
    public:
    Archer(std::string id);
    ~Archer();
};

class Mage:public Enemy{
    public:
    Mage();
    ~Mage();
    void OnTurn(BattleContext& ctx)override;
    protected:
    int index=0;
};
class Sg:public Enemy{
    public:
    Sg(std::string id);
    ~Sg();
    int TakeDamage(int damage) override;
    protected:
    float resist_=0.3;
};
class Dragon:public Enemy{
    public:
    Dragon();
    ~Dragon();
    int TakeDamage(int damage) override;
    void OnTurn(BattleContext& ctx)override;
    int Power()const override;
    protected:
    float r1=0.5,r2=0,r3=0.1;
    int statue_=0;
    int index=0;
    int weak=0;
};

class Soul:public Enemy{
    public:
    Soul();
    ~Soul();
    int TakeDamage(int damage) override;
    void OnTurn(BattleContext& ctx)override;
    protected:
    float resist_=0.3;
    int index=0;
};


}// namespace abyss

#endif  // ENEMY_H_
