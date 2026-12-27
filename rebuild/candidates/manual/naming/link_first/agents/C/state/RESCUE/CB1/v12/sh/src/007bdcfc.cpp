// NThingShot::CTCShotDefinitionMultiArrow::GetShotDamage() const -- the base's damage times the shooter's factor per arrow
// Leaf: ?GetShotDamage@CTCShotDefinitionMultiArrow@NThingShot@@UBEMXZ
// Retail: Fable.exe 0x007BDCFC, 123 bytes. Slot 31 of the class table 0x0126DF34 (CTCShotDefinitionMultiArrow).
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CBaseIntelligentPointer::GetPItem 0x00A01B50, IS_THING_ALIVE 0x0040DCE0, CTCMultiArrow::GetPerArrowDamageMultiplier 0x007CBF50,
//   NThingShot::CTCShotDefinitionBase::GetShotDamage 0x007BEE10.
// CTCMultiArrow stands here with the one function the row calls: its shared header does not have GetPerArrowDamageMultiplier.
// Size mode with a frame pointer (`#pragma optimize("y", off)` and `("s", on)`), as the entry at an odd address and `leave` show.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#include "engine/NThingShot_CTCShotDefinitionMultiArrow.h"
class CTCMultiArrow : public CTCBase { public:
    float GetPerArrowDamageMultiplier() const;      // 0x007CBF50
};
template <class T> bool __fastcall IS_THING_ALIVE(const T& thing);   // 0x0040DCE0 (CThing*)

#pragma optimize("y", off)
#pragma optimize("s", on)
float NThingShot::CTCShotDefinitionMultiArrow::GetShotDamage() const
{
    float multiplier = 1.0f;
    if (IS_THING_ALIVE<CThing*>(GetPShooter())) {
        const CTCMultiArrow* multi_arrow;
        if (GetPShooter()->PeekTC(TCI_MULTI_ARROW, &multi_arrow))
            multiplier = multi_arrow->GetPerArrowDamageMultiplier();
    }
    return CTCShotDefinitionBase::GetShotDamage() * multiplier;
}
#pragma optimize("", on)
