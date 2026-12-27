// Leaf: ??0CEventHitThing@NEntityEvents@@QAE@ABVCThing@@AAV2@_N22PBV2@22@Z
// NEntityEvents::CEventHitThing::CEventHitThing(const CThing&, CThing& thing, bool a, bool b, bool c, const CThing*, bool d, bool e) -- the event base (type 0), this class's vtable, the intelligent pointer at +8 set to the thing, five flag bytes at +0x10..+0x14 from the third, fourth, fifth, seventh and eighth arguments
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008110A0, length 85 bytes.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 and SetPItem @ 0x00A01B90 (on +8; the CIntelligentPointer vtable 0x01238C6C stored between
// them). Vtable 0x01272390 = NEntityEvents::CEventHitThing (rtti-vtables.tsv). Shape: the five bytes are loaded into cl/dl/al in pairs and stored in order; the
// first and sixth arguments are unused; `ret 20h`.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
#include "engine/CThing.h"
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CEVENTHITTHING_CANONICAL_BASE
#include "engine/NEntityEvents_CEventHitThing.h"

// Ego_r + FableWin ??0CEventHitThing@NEntityEvents@@QAE@ABVCThing@@AAV2@_N22PBV2@22@Z; the first and the sixth argument are not used.
NEntityEvents::CEventHitThing::CEventHitThing(const CThing&, CThing& thing, bool hit_enemy, bool used_melee_weapon, bool used_ranged_weapon,
    const CThing*, bool flourish, bool decapitate)
    : PThingHit(&thing), HitEnemy(hit_enemy), UsedMeleeWeapon(used_melee_weapon), UsedRangedWeapon(used_ranged_weapon), Flourish(flourish),
      Decapitate(decapitate)
{
}
