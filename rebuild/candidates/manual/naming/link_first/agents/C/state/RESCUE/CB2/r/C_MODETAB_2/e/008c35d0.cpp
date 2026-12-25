// Grade: RELOCATION_MATCH (Fable landing 2026-10-19 after the Codex review hold: test exercises a hand-written stand-in, not the candidate)
// NCreatureMode::CModeBriarRoseTeleportInvulnerable::CModeBriarRoseTeleportInvulnerable(CThing& thing, CThingCreatureBase& target)
//   -- CModeStandBase(thing), own vtable, the "INVULNERABLE" animation filter, PTarget = target, PEffect = null
// Leaf: ??0CModeBriarRoseTeleportInvulnerable@NCreatureMode@@QAE@AAVCThing@@AAVCThingCreatureBase@@@Z
// Naming (PLAN7 Q2, 2026-12-18): the self is now the PDB reference form ??0CModeBriarRoseTeleportInvulnerable@NCreatureMode@@QAE@AAVCThing@@AAVCThingCreatureBase@@@Z
//   (symbol map P1 cf,ref1,cdxr; was the pointer form ...@@QAE@PAVCThing@@PAVCThingCreatureBase@@@Z). Signature only: the bytes are the same.
// Naming (agent BEH standbase run, 2026-12-06; T3 nf314): the row-local model now spells CModeStandBase::CModeStandBase(CThing&) 0x00861E00 = ??0CModeStandBase@@QAE@AAVCThing@@@Z, as both PDB name sets do (was the `CThing*` / global-namespace spelling; NAME_FIXES). Rename only: the object equals HEAD's under that map.
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C35D0 (`ret 8`); called from 0x008C1F3E. Vtable 0x01280228 =
//   NCreatureMode::CModeBriarRoseTeleportInvulnerable (rtti-vtables.tsv).
// Callees: CModeStandBase::CModeStandBase(CThing*) @ 0x00861E00 (manifest label "CTCCreatureNavigation" is propagated),
//   CCharString @ 0x0099EBF0 / 0x0099E4B0 / operator= 0x0099EFB0 / ~ 0x0099EAE0, CRC Calc @ 0x004014A0,
//   CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 / SetPItem @ 0x00A01B90.
// Shape: the filter (vtable 0x01267568 = CAnimFilterOfGroup) is built from an implicit CCharString conversion of the
//   literal (temporary destroyed after the filter); its CRC is ONE `p ? .. : ..` pair of guards that VC folds into a
//   single null test; then PTarget (vtable 0x0123E7D8, CIntelligentPointer<CThingCreatureBase>) and PEffect (vtable
//   0x01238C6C, CIntelligentPointer<CThing>). Timer is left uninitialised.
// Layout: PDB (Ego_r) CModeBriarRoseTeleportInvulnerable; retail offsets equal the PDB: CModeStandBase 0x68,
//   Filter +0x68 (0xc), Timer +0x74, PTarget +0x78, PEffect +0x80. Local model: no engine/ header for these classes.
// Class (account C, 2026-12-24): the shared engine/CModeStandBase.h and engine/CAnimFilterOfGroup.h in place of the local copies; the class table 0x01280228 has retail's 12 slots.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CIntelligentPointer.h"
namespace NCreatureMode {
class CModeBriarRoseTeleportInvulnerable : public CModeStandBase {
public:
    CModeBriarRoseTeleportInvulnerable(CThing& thing, CThingCreatureBase& target);// 0x008C35D0
    virtual unsigned long GetType() const;                               // slot 1, 0x008C3680
    virtual void FrameUpdate();                                          // slot 3, 0x008E8830
    virtual const CAnimFilterBase& GetAnimFilter() const;                // slot 4, 0x008C3690
    virtual void OnActivate();                                           // slot 5, 0x008E7A00
    virtual void OnDeactivate();                                         // slot 6, 0x008E7850
    virtual bool IsRemoveOnDeactivate() const;                           // slot 11, 0x008C36A0
private:
    CAnimFilterOfGroup Filter;                                           // +0x68
    long Timer;                                                          // +0x74
    CIntelligentPointer<CThingCreatureBase> PTarget;                     // +0x78
    CIntelligentPointer<CThing> PEffect;                                 // +0x80
};
CModeBriarRoseTeleportInvulnerable::CModeBriarRoseTeleportInvulnerable(CThing& thing, CThingCreatureBase& target)
    : CModeStandBase(thing), Filter("INVULNERABLE"), PTarget(&target)
{
}
}
