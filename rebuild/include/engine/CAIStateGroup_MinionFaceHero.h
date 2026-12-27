#ifndef FABLE_ENGINE_CAISTATEGROUP_MINIONFACEHERO_H
#define FABLE_ENGINE_CAISTATEGROUP_MINIONFACEHERO_H

#ifdef FABLE_RETAIL_CAISTATEGROUP_MINIONFACEHERO
// Retail opt-in (Codex pass 24): both PDBs name the IsRunnable override. Ego_r gives the
// Hero pointer at +0x14 and FrameLastLookedAtHero at +0x1c, corroborated by 0x00935580.
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"

class CThingPlayerCreature;

class CAIStateGroup_MinionFaceHero : public CAIStateGroupBase {
public:
    virtual bool IsRunnable();
#ifdef FABLE_RETAIL_CAISTATEGROUP_MINIONFACEHERO_INITIALISE
    // NF476 add-only nested opt-in (row 0x00902045, T3 nf374): the slot-1 override, Ego_r.pdb / FableWin.pdb
    // ?Initialise@CAIStateGroup_MinionFaceHero@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z (public virtual;
    // retail vftable 0x0128B3D4 slot 1 = 0x00902045). Declaration only; it changes the emitted ??_7 slot 1 of an includer that emits the
    // table, so it stays off the default view. Needs FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS (the base virtual and EScriptAIPriority).
    virtual void Initialise(CAIBrain& brain, CThingAICreature& creature, long priority, EScriptAIPriority scriptPriority,
                            const CCharString& name);                    // slot 1 0x00902045
#endif
private:
    CIntelligentPointer<const CThingPlayerCreature> Hero;
    unsigned long FrameLastLookedAtHero;
#ifdef FABLE_RETAIL_CAISTATEGROUP_MINIONFACEHERO_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x0090209E CAIStateGroup_MinionFaceHero::Alloc, which tail-jumps to it): the out-of-line default
    // constructor 0x008FEFB9 ??0CAIStateGroup_MinionFaceHero@@QAE@XZ (Ego_r.pdb + FableWin.pdb; public) and the static factory
    // ?Alloc@CAIStateGroup_MinionFaceHero@@SIPAVCAIStateGroupBase@@XZ (Ego_r.pdb + FableWin.pdb). Also the vtable-slot-12 override
    // ?Update@CAIStateGroup_MinionFaceHero@@UAEXXZ (Ego_r.pdb + FableWin.pdb; public virtual): CAIStateGroupBase::Update is pure, so
    // without it the class is abstract. Declarations only, no layout change.
public:
#ifndef FABLE_RETAIL_CAISTATEGROUP_MINIONFACEHERO_IMPLICIT_CTOR   // opt-in (account C, 2026-12-26; row 0x008FEFB9), rule R1: both PDBs mark this constructor compiler-generated and the class has an Alloc factory; the macro drops the declaration
    CAIStateGroup_MinionFaceHero();                                       // 0x008FEFB9
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUP_MINIONFACEHERO_OVERRIDES   // opt-in (account C, 2026-12-26): the own virtual functions of the class table that the branch leaves out, names and letters of the PDBs
public:
    virtual void Cleanup();                                                      // slot 9  0x00935530
public:
#endif
    static class CAIStateGroupBase* FABLE_FASTCALL Alloc();
    public: virtual void Update();
#endif
};
FABLE_STATIC_ASSERT_AT(19, sizeof(CAIStateGroup_MinionFaceHero) == 0x20);
#elif defined(FABLE_RETAIL_CAISTATEGROUP_MINIONFACEHERO_INITIALISE)
#error FABLE_RETAIL_CAISTATEGROUP_MINIONFACEHERO_INITIALISE needs FABLE_RETAIL_CAISTATEGROUP_MINIONFACEHERO (the retail view)
#endif

#endif
