// __fastcall this=ecx, flags=stack. base /O2 /Oy (no pragma). family len30 x22 (template 00412b00)
// Leaf: ?VecDel@T@@QAEPAXI@Z
struct T { void Dtor_00c3caa0(); void* VecDel(unsigned flags); };
void __cdecl operator delete(void* p);
#include "engine/CodaMemory.h"   // 0x00C3C370 CodaFree (the GameCODA SDK Memory.obj name the target row defines; C linkage)
void* T::VecDel(unsigned flags) {
    this->Dtor_00c3caa0();
    if (flags & 1) CodaFree(this);
    return this;
}