#ifndef FABLE_ENGINE_CAISTATEGROUP_BANDITSITROUNDCAMPFIRE_H
#define FABLE_ENGINE_CAISTATEGROUP_BANDITSITROUNDCAMPFIRE_H
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
class CThingObject;
// Both original PDB class records; retail native fields start at14 after CAIStateGroupBase.
class CAIStateGroup_BanditSitRoundCampfire:public CAIStateGroupBase {
#ifdef FABLE_RETAIL_CAISTATEGROUP_BANDITSITROUNDCAMPFIRE_ISSTILLVALID
 // Opt-in (NF404, row 0x0093A890; needs FABLE_RETAIL_CAISTATEGROUPBASE + _MEMBERS for the base slot): the slot-5 override Ego_r.pdb
 // 0x0095DCE0 / FableWin.pdb 0x02B7DC90 ?IsStillValid@CAIStateGroup_BanditSitRoundCampfire@@UBE_NXZ (public; retail vtable 0x0128B78C
 // slot 5 = 0x0093A890: IS_THING_ALIVE(PCampfire +0x14)). Declaration only (an override: no vtable change).
public:
 virtual bool IsStillValid() const;
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUP_BANDITSITROUNDCAMPFIRE_INITIALISE
 // NF476 add-only nested opt-in (row 0x0093A500, T3 nf374): the slot-1 override, Ego_r.pdb 0x0095D920 / FableWin.pdb 0x02B7D150
 // ?Initialise@CAIStateGroup_BanditSitRoundCampfire@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z (public virtual;
 // retail vtable 0x0128B78C slot 1 = 0x0093A500). Declaration only; it changes the emitted ??_7 slot 1 of an includer that emits the table,
 // so it stays off the default view. Needs FABLE_RETAIL_CAISTATEGROUPBASE + _MEMBERS (the base virtual and EScriptAIPriority).
public:
 virtual void Initialise(CAIBrain& brain, CThingAICreature& creature, long priority, EScriptAIPriority scriptPriority, const CCharString& name);
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUP_BANDITSITROUNDCAMPFIRE_INITCREATUREPOSITION
 // Add-only opt-in (b1208 run 19, row 0x0093AA40): the slot-3 override, FableWin.pdb 0x02B7D360
 // ?InitCreaturePosition@CAIStateGroup_BanditSitRoundCampfire@@UAE_NXZ (public virtual; the CAIStateGroupBase slot 3 0x008FD270).
 // Declaration only (an override: no new slot); it changes the emitted ??_7 slot 3 of an includer that emits the table.
public:
 virtual bool InitCreaturePosition();
#endif
private:
 CThingObject* GetPNearCampfire()const;
#ifdef FABLE_RETAIL_CAISTATEGROUP_BANDITSITROUNDCAMPFIRE_EATDRINK
 // Opt-in (rows 0x0093A5C0, 0x0093A8C0): Ego_r.pdb and FableWin.pdb, private. Declarations only.
 bool Eat();                                                             // 0x0093A5C0
 bool Drink();                                                           // 0x0093A8C0
#endif
 CIntelligentPointer<CThingObject> PCampfire;
 long SeatPosIndex;bool GotSeatPos;bool Sitting;
 unsigned long FrameToNextSitOnSeat,FrameToNextCheckIsRunnable;
 bool WasCarryingWeapon;
#ifdef FABLE_RETAIL_CAISTATEGROUP_BANDITSITROUNDCAMPFIRE_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x009022AA CAIStateGroup_BanditSitRoundCampfire::Alloc, which tail-jumps to it): the out-of-line
    // default constructor 0x008FF4A2 ??0CAIStateGroup_BanditSitRoundCampfire@@QAE@XZ (Ego_r.pdb + FableWin.pdb; public) and the static
    // factory ?Alloc@CAIStateGroup_BanditSitRoundCampfire@@SIPAVCAIStateGroupBase@@XZ (Ego_r.pdb + FableWin.pdb). Also the vtable-slot-12
    // override ?Update@CAIStateGroup_BanditSitRoundCampfire@@UAEXXZ (Ego_r.pdb + FableWin.pdb; public virtual): CAIStateGroupBase::Update
    // is pure, so without it the class is abstract. Declarations only, no layout change.
public:
#ifndef FABLE_RETAIL_CAISTATEGROUP_BANDITSITROUNDCAMPFIRE_IMPLICIT_CTOR   // opt-in (account C, 2026-12-26; row 0x008FF4A2), rule R1: both PDBs mark this constructor compiler-generated and the class has an Alloc factory; the macro drops the declaration
    CAIStateGroup_BanditSitRoundCampfire();                               // 0x008FF4A2
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUP_BANDITSITROUNDCAMPFIRE_OVERRIDES   // opt-in (account C, 2026-12-26): the own virtual functions of the class table that the branch leaves out, names and letters of the PDBs
public:
    virtual void OnReplace();                                                    // slot 10 0x0093AFC0
    virtual bool IsRunnable();                                                   // slot 11 0x0093AE80
public:
#endif
    static class CAIStateGroupBase* FABLE_FASTCALL Alloc();
    public: virtual void Update();
#endif
};
FABLE_STATIC_ASSERT_AT(22, sizeof(CAIStateGroup_BanditSitRoundCampfire)==48);
#endif
