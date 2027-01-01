// 三关配置的声明
#ifndef STAGES_H_
#define STAGES_H_

#include "army_manager.h"

namespace abyss {
void SetupStage(int index,ArmyManager& army);
void Stage1();
void Stage2();
void Stage3();

// 在这里声明构造三关的函数

}  // namespace abyss

#endif  // STAGES_H_
