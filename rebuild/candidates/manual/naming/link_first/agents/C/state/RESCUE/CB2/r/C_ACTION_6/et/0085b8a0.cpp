#include "rebuild_abi.h"
#include <cstdio>
class CCreatureActionHeroJump { public: virtual bool IsPreventingNormalMovement() const; char p04[0x0c]; int f10; char p14[0x1c-0x14]; int f1c; };   // 0x0085B8A0; +0x10 TotalTime, +0x1C FramesRunning
int main(){ char b[0x20]; CCreatureActionHeroJump& o=*reinterpret_cast<CCreatureActionHeroJump*>(b); o.f10=5; o.f1c=2; if(o.CCreatureActionHeroJump::IsPreventingNormalMovement()!=1){std::printf("B1");return 1;} o.f1c=10; if(o.CCreatureActionHeroJump::IsPreventingNormalMovement()!=0){std::printf("B2");return 1;} std::printf("RB_85b8a0_OK\n"); return 0; }
