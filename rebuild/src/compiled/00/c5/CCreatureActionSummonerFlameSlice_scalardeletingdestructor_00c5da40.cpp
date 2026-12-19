// __fastcall this=ecx, flags=stack. base /O2 /Oy (no pragma). family len30 x22 (template 00412b00)
// Leaf: ?ScalarDeletingDestructor@CCreatureAction_SummonerFlameSlice@@QAEPAXI@Z
class CCreatureAction_SummonerFlameSlice { public: void Dtor(); void* ScalarDeletingDestructor(unsigned flags); };
void __cdecl operator delete(void* p);
#include "engine/CodaMemory.h"   // 0x00C3C370 CodaFree (the GameCODA SDK Memory.obj name the target row defines; C linkage)
void* CCreatureAction_SummonerFlameSlice::ScalarDeletingDestructor(unsigned flags) {
    this->Dtor();
    if (flags & 1) CodaFree(this);
    return this;
}