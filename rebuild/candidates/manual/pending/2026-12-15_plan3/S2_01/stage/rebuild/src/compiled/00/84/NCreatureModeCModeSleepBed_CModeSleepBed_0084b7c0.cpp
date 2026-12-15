// NCreatureMode::CModeSleepBed::CModeSleepBed(CThing& thing, const CCharString& sleepAnimName, const CCharString& group) -- CModeBase(thing), own vtable, the animation-group filter, the sleep animation name, a null remove-action pointer
// Leaf: ??0CModeSleepBed@NCreatureMode@@QAE@AAVCThing@@ABVCCharString@@1@Z
// Naming (NF157, 2026-11-20; PRIORITY q11875): the thing parameter is a reference, as Ego_r.pdb 0x00526B40 and FableWin.pdb 0x01DD9540 spell
//   this 3-argument constructor (??0CModeSleepBed@NCreatureMode@@QAE@AAVCThing@@ABVCCharString@@1@Z; was PAVCThing). The row's local CModeBase
//   stand-in (0x0073EAC0, its binding unchanged) took the pointer then (plan 3 kit S2_01: now the shared CModeBase(CThing&)). Its only landed caller
//   0x00969CB0 binds the new spelling in the same hand-back.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0084B7C0, length 59 bytes.
// Callees: CTCCreatureModeManager::CModeBase::CModeBase(CThing&) @ 0x0073EAC0, CAnimFilterOfGroup::CAnimFilterOfGroup(const CCharString&)
// @ 0x0073E8F0, CCharString::CCharString(const CCharString&) @ 0x0099EC30 (all as in landed sources).
// Identity: vtable 0x01275760 = NCreatureMode::CModeSleepBed (rtti-vtables.tsv); the manifest's
// "CTCCarriedActionUseTrophy::CTCCarriedActionUseTrophy" label is propagated and rejected.
// Layout: Ego_r.pdb CModeSleepBed (0x34 bytes): CModeBase 0x1c, Filter +0x1c (CAnimFilterOfGroup, 0xc),
// SleepAnimName +0x28, PRemoveAction +0x2c (CCountedPointer<CCreatureActionBase>, two zeroed words).
// Shape: the third argument feeds the filter and the second the name (argument order fixed by the
// `[esp+10h]` / `[esp+0Ch]` loads); init-list order = declaration order; the counted pointer's own
// inline constructor zeroes both words through the shared zero register.
// Plan 3 kit S2_01 (owner port, pick-any form): retail has no call to 0x0084B7C0 from 0x00848DB0 CCreatureAction_GetInBed::PerformAction,
//   which expands this constructor (direct calls 0x0073EAC0 / 0x0073E8F0 / 0x0099EC30 and the vtable store); 0x0084B7C0 is the out-of-line
//   copy of an inline, called by 0x00969CB0. Once 0x00848DB0's local class took its RTTI name (.?AVCModeSleepBed@NCreatureMode@@), both
//   objects define this symbol, so the constructor is now the class's inline (pick-any COMDAT, identical in both objects: comdat_cmp) on the
//   shared CTCCreatureModeManager::CModeBase (FABLE_RETAIL_CMODEBASE_CTOR, the PDB spelling ??0CModeBase@CTCCreatureModeManager@@QAE@AAVCThing@@@Z;
//   was a local CModeBase(CThing*) stand-in), and a placement-new helper references it so this object still emits it.
#define FABLE_RETAIL_CMODEBASE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
class CTCBase;
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CCountedPointer.h"
class CCreatureActionBase;

class CAnimFilterOfGroup { public:                         // vtable 0x01267568
    virtual void v00();
    CCharString   Group;                            // +4
    unsigned long GroupCRC;                         // +8
    CAnimFilterOfGroup(const CCharString& group);   // 0x0073E8F0
};

#include "engine/CTCCreatureModeManager.h"
#include <new>

namespace NCreatureMode {

class CModeSleepBed : public CTCCreatureModeManager::CModeBase { public:   // vtable 0x01275760
    CAnimFilterOfGroup                    Filter;          // +0x1c
    CCharString                           SleepAnimName;   // +0x28
    CCountedPointer<CCreatureActionBase>  PRemoveAction;   // +0x2c
    virtual ~CModeSleepBed();                              // 0x0084B840 (landed row; declared so this object does not emit an implicit copy)
    virtual unsigned long GetType() const;
    CModeSleepBed(CThing& thing, const CCharString& sleepAnimName, const CCharString& group)
        : CTCCreatureModeManager::CModeBase(thing)
        , Filter(group)
        , SleepAnimName(sleepAnimName)
    {
    }
};

}

namespace {
// Fidelity: scaffolding, not retail (nf86 / nf88, as kit r25's 0x00A78680 and kit o03's 0x00550A20): references the class's inline
//   constructor so this object emits its pick-any COMDAT, the graded leaf; the helper itself is not a retail function.
void ReferenceSleepBedCtor(void* storage, CThing& thing, const CCharString& sleepAnimName, const CCharString& group)
{
    new (storage) NCreatureMode::CModeSleepBed(thing, sleepAnimName, group);
}
}
