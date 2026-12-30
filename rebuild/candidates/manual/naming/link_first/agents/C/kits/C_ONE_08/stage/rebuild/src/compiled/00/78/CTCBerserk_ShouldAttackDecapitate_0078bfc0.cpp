// CTCBerserk::ShouldAttackDecapitate() -- roll a random number in [0, 1) from the world seed and compare it with the def's decapitation chance for the current spell level
// Leaf: ?ShouldAttackDecapitate@CTCBerserk@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0078BFC0, length 59 bytes (+ int3 padding).
// Callees: the world accessor @ 0x00686A80 (a thiscall CTCBase member that never reads this: the game
// singleton @ 0x013B8A1C, +0x24; manifest "CViewBase::GetDisplayEngine" is propagated), CWorld::GetWorldSeed @ 0x0049D810
// (landed name; manifest "CVertexBufferWin32::DoSizeof" is propagated), GFFloatRandom(float, unsigned
// long*) @ 0x004978A0 (__fastcall: the range on the stack, the seed in ecx).
// Layout: engine/CTCBerserk.h SpellLevel +0x44; PDef +0x68. The def's chance per
// level (the data pointer of a vector<float> at +0x138) has a descriptive name here.
// Shape: the chance's address is formed before the calls (a pointer local in esi); the accessor is a
// MEMBER (ecx = this stays live into the call, so the index is loaded into edx, not ecx); `fcomp ;
// test ah,41h ; jp` on the false edge is `random <= chance`; `mov eax,1` / `xor eax,eax` is the
// comparison returned as it is.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTCBERSERK_HIT_EFFECT
#define FABLE_RETAIL_CTCBERSERK_DAMAGE_DECAPITATE_ONE
#include "engine/CWorld.h"
#include "engine/CTCBerserk.h"

float __fastcall GFFloatRandom(float range, unsigned long* seed);          // 0x0099E820
class CSpecialAbilitiesBerserkDef : public CDefPointeeBase { public:       // the members that this row reads
    unsigned char _pad00[0x138 - sizeof(CDefPointeeBase)];
    float*        DecapitateChances;                                       // +0x138
};

bool CTCBerserk::ShouldAttackDecapitate() const
{
    const float& chance = PDef->DecapitateChances[SpellLevel];
    return GFFloatRandom(1.0f, PeekWorld().GetWorldSeed()) <= chance;
}
