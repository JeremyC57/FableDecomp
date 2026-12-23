// Leaf: ?CCombatWheel_ResetRings@@YIXPAURingVec@@@Z
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
extern "C" void __cdecl free(void* block);   // 0x00BFEA14 (MSVCR71)
struct RingVec { CCharString* first; CCharString* last; };

void __fastcall CCombatWheel_ResetRings(RingVec* self)
{
    CCharString* p = self->first;
    CCharString* e = self->last;
    while (p != e) {
        p->~CCharString();
        p++;
    }
    if (self->first)
        free(self->first);
}
