#ifndef FABLE_ENGINE_CAISTATEGROUP_SITFORMEAL_H
#define FABLE_ENGINE_CAISTATEGROUP_SITFORMEAL_H
#include "engine/CAIStateGroup_UsesSeat.h"
#ifdef FABLE_RETAIL_CAISTATEGROUP_SITFORMEAL_ALLOC_DECLS
// Opt-in (agent BEH, 2026-12-06, row 0x009024F0): the class below names CThing without declaring it, so the header compiles only after an
// include that does; this forward declaration (class key V, Ego_r.pdb) lets a row include it alone. Declaration only, no layout change.
class CThing;
#endif
class CAIStateGroup_SitForMeal : public CAIStateGroup_UsesSeat {
private:
    bool GetFoodFromCookingPot();
    bool IsMealTime() const;
    CIntelligentPointer<CThing> PPot;
    long ActionPointIndex;
    bool HoldingBowl;
    long DayLastAte;
#ifdef FABLE_RETAIL_CAISTATEGROUP_SITFORMEAL_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x009024F0 CAIStateGroup_SitForMeal::Alloc, which tail-jumps to it): the out-of-line default
    // constructor 0x008FFF74 ??0CAIStateGroup_SitForMeal@@QAE@XZ (Ego_r.pdb + FableWin.pdb; public) and the static factory
    // ?Alloc@CAIStateGroup_SitForMeal@@SIPAVCAIStateGroupBase@@XZ (Ego_r.pdb + FableWin.pdb). Also the vtable-slot-12 override
    // ?Update@CAIStateGroup_SitForMeal@@MAEXXZ (Ego_r.pdb + FableWin.pdb; protected virtual): CAIStateGroupBase::Update is pure, so without
    // it the class is abstract. Declarations only, no layout change.
public:
    // R1: compiler-generated in Ego_r + FableWin
    CAIStateGroup_SitForMeal();                                           // 0x008FFF74
    static class CAIStateGroupBase* FABLE_FASTCALL Alloc();
    protected: virtual void Update();
#endif
};
FABLE_STATIC_ASSERT_AT(13, sizeof(CAIStateGroup_SitForMeal)==0x48);
#endif
