#include "battle.h"
#include "report.h"
#include "stages.h"

namespace abyss {

// 在这里实现三关的主循环

void RunAllStages() {
        StageMark(1,"腐化前哨");
        Stage1();
        StageMark(2,"深渊召唤");
        Stage2();
        StageMark(3,"深渊巨龙");
        Stage3();
        std::cout<< "WIN" << "\n";
    }
}  // namespace abyss