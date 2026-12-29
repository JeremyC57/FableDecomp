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
#ifdef FABLE_RETAIL_CAISTATEGROUP_SITFORMEAL_GETPCOOKINGPOT_DECLS
    // Ego_r.pdb / FableWin.pdb ?GetPCookingPot@CAIStateGroup_SitForMeal@@ABEPAVCThing@@XZ and
    // ?GetPFreeChair@CAIStateGroup_SitForMeal@@ABEPAVCThingObject@@XZ (private). Declarations only.
    CThing* GetPCookingPot() const;                                       // 0x00945A90
    class CThingObject* GetPFreeChair() const;                            // 0x00945B10
#endif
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
#ifndef FABLE_RETAIL_CAISTATEGROUP_SITFORMEAL_IMPLICIT_CTOR   // opt-in (account C, 2026-12-26; row 0x008FFF74), rule R1: both PDBs mark this constructor compiler-generated and the class has an Alloc factory; the macro drops the declaration
    CAIStateGroup_SitForMeal();                                           // 0x008FFF74
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUP_SITFORMEAL_OVERRIDES   // opt-in (account C, 2026-12-26): the own virtual functions of the class table that the branch leaves out, names and letters of the PDBs
protected:
    virtual bool InitCreaturePosition();                                         // slot 3  0x00945CB0
public:
    virtual void Cleanup();                                                      // slot 9  0x00945620
protected:
    virtual bool IsRunnable();                                                   // slot 11 0x00945B90
    virtual void InitStateGroup(const CWorld& world, CThingAICreature& creature); // slot 13 0x009454B0
    virtual bool IsStateGroupStillValid() const;                                 // slot 14 0x00945610
public:
#endif
    static class CAIStateGroupBase* FABLE_FASTCALL Alloc();
    protected: virtual void Update();
#endif
};
FABLE_STATIC_ASSERT_AT(13, sizeof(CAIStateGroup_SitForMeal)==0x48);
#endif
