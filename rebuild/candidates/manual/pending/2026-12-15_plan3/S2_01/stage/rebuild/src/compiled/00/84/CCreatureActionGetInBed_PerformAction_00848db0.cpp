// CCreatureAction_GetInBed::PerformAction() -- push a new NCreatureMode::CModeSleepBed(creature, SleepAnimName, AnimGroup) onto the creature's mode manager, then when the bed is alive and has a CTCBed component start its get-in animation (BedGetInAnim, BedSleepAnim) or, with no animation, just mark the bed as occupied
// Leaf: ?PerformAction@CCreatureAction_GetInBed@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00848DB0, length 343 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface 0x31 =
// CTCCreatureModeManager, bit 17 of +0x24, untested; 0x35 = CTCBed, bit 21 of +0x24, tested), operator new @ 0x00BFEA1A (0x34-byte
// mode, 12-byte count block), CModeBase::CModeBase(CThing*) @ 0x0073EAC0, CAnimFilterOfGroup(const CCharString&) @ 0x0073E8F0,
// CCharString copy ctor @ 0x0099EC30, CTCCreatureModeManager::AddMode(CCountedPointer<CModeBase>) @ 0x0073ACC0, CTCBed::
// StartGetInBedAnimation(long, long) @ 0x007469C0; count-block destroy fn 0x007180B0; CModeSleepBed vtable 0x01275760.
// Layout: retail CCreatureActionBase is 0xa8 bytes (the PDB header is 12 larger): PBed +0xa8, AnimGroup +0xb0, SleepAnimName +0xb4,
// BedGetInAnim +0xb8, BedSleepAnim +0xbc; CTCBed +0x0c Empty (the landed 0x007469C0 naming).
// Shape: GetTC written as the end/hit ternary leaves the bed component in ecx for the call; the mode ctor is inline (base ctor, vtable, filter, name copy, two zeroed longs); the counted pointer is built in the
// argument area with its null-checked count block (the mode was never dereferenced); IS_THING_ALIVE on PBed then HasTC/GetTC.
// Naming (NF147, 2026-11-20; q6408): the local SCountBlock / CCountedPointer<T> template (inline ctor storing the Destroy_007180b0
//   stand-in) / CModeBase(CThing*) / CTCCreatureModeManager models replaced by the shared engine/CCountedPointer.h (default inline (T*) ctor)
//   and engine/CTCCreatureModeManager.h (ADDMODEPOINTER; FABLE_RETAIL_CMODEBASE_CTOR, nested CModeBase); 0x0073ACC0 now binds the Ego_r.pdb
//   ?AddMode@CTCCreatureModeManager@@QAE_NV?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@@Z, 0x0073EAC0 the PDB
//   ??0CModeBase@CTCCreatureModeManager@@QAE@AAVCThing@@@Z and the block's deleter 0x007180B0 its self spelling
//   ?DeleteData@?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@SIXPAX@Z. The header-less mode class keeps its token (vtable symbol
//   unchanged), now on the shared CModeBase (the landed 0x0096DBC0 shape), allocation 0x34 unchanged.
// NF566 (2026-12-01; RN565-2, NF565 held row): the self onto engine/CCreatureAction_GetInBed.h (FABLE_RETAIL_CCREATUREACTION_GETINBED:
//   public virtual void PerformAction, members PBed +0xA8 .. BedSleepAnim +0xBC) over the retail CCreatureActionBase (FULL_MEMBERS: PCreature
//   +0x08). Ego_r.pdb 0x00523FD0 / FableWin.pdb 0x01DD9210 ?PerformAction@CCreatureAction_GetInBed@@UAEXXZ at slot 3 of their vftables
//   (retail 0x01291BFC slot 3); slot 2 0x00692DB0 agree_pdb, slot 4 0x00694430 agree_pdb in the 0x008421C0 run (RN565-2). The PDB-named
//   IS_THING_ALIVE (engine/CThing.h PASS30) replaces the row-local helper. The mode / filter / bed component models stay as HEAD had them
//   (engine/CTCBed.h declares no StartGetInBedAnimation and keeps Empty private; no CModeSleepBed header): debt, not this row's naming.
//   Was ?PerformAction@CCreatureAction_GetInBed@@QAEXXZ (a non-virtual row-local spelling).
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_ADDMODEPOINTER
#define FABLE_RETAIL_CMODEBASE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CTHING_IS_THING_ALIVE_PASS30
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CCREATUREACTION_GETINBED
class CTCBase;
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_GetInBed.h"

class CAnimFilterOfGroup { public:                     // 12 bytes
    unsigned char _body[0xc];
    CAnimFilterOfGroup(const CCharString& group);   // 0x0073E8F0
};
#include "engine/CTCCreatureModeManager.h"
namespace NCreatureMode {   // plan 3 kit S2_01: RTTI .?AVCModeSleepBed@NCreatureMode@@ at vftable 0x01275760 (was a global stand-in)
struct CModeSleepBed : CTCCreatureModeManager::CModeBase {   // retail sizeof 0x34, vtable 0x01275760
    CAnimFilterOfGroup AnimFilter;              // +0x1c
    CCharString SleepAnimName;                  // +0x28
    long GetInAnim;                             // +0x2c
    long SleepAnim;                             // +0x30
    CModeSleepBed(CThing& creature, const CCharString& animName, const CCharString& group)   // 0x0084B7C0 ??0CModeSleepBed@NCreatureMode@@QAE@AAVCThing@@ABVCCharString@@1@Z: retail builds AnimFilter from the third argument
        : CTCCreatureModeManager::CModeBase(creature), AnimFilter(group), SleepAnimName(animName), GetInAnim(0), SleepAnim(0) {}
    virtual unsigned long GetType() const;
};
}
using NCreatureMode::CModeSleepBed;
class CTCBed { public:
    unsigned char _pad[0xc];
    bool Empty;                                 // +0x0c
    void StartGetInBedAnimation(long getInAnim, long sleepAnim);   // 0x007469C0
};

void CCreatureAction_GetInBed::PerformAction()
{
    CTCCreatureModeManager* modeManager;
    PCreature.Get()->GetTC(TCI_ENTITY_MODE_MANAGER, &modeManager);
    CModeSleepBed* mode = new CModeSleepBed(*PCreature.Get(), SleepAnimName, AnimGroup);
    modeManager->AddMode(CCountedPointer<CTCCreatureModeManager::CModeBase>(mode));
    if (IS_THING_ALIVE(PBed)) {
        CThing* bedThing = PBed.Get();
        if (bedThing->HasTC(TCI_BED)) {
            CTCBed* bed = ((CTCBed*)&bedThing->GetTC(TCI_BED));
            if (BedGetInAnim)
                bed->StartGetInBedAnimation(BedGetInAnim, BedSleepAnim);
            else
                bed->Empty = false;
        }
    }
}
