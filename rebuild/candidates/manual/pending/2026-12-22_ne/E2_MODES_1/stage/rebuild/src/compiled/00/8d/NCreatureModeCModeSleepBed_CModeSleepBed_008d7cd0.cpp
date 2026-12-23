// NCreatureMode::CModeSleepBed::CModeSleepBed(CThing*) -- CModeBase(thing), own vtable, the "SLEEP_BED" filter, SleepAnimName copied from the default sleep-animation global, a null remove-action pointer
// Leaf: ??0CModeSleepBed@NCreatureMode@@QAE@AAVCThing@@@Z
// Naming (NF455, r454b): the constructor takes `CThing&`, ??0CModeSleepBed@NCreatureMode@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CModeSleepBed@NCreatureMode@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D7CD0 (`ret 4`). Vtable 0x01275760 = NCreatureMode::CModeSleepBed.
// Callees: CModeBase::CModeBase(CThing&) @ 0x0073EAC0, CCharString(const char*, long) @ 0x0099EBF0, CCharString() @ 0x0099E4B0,
// operator= @ 0x0099EFB0, ~CCharString @ 0x0099EAE0, CRC @ 0x004014A0, CCharString(const CCharString&) @ 0x0099EC30.
// Global: the default sleep animation name (a CCharString) @ 0x013BAFD4.
// Layout: Ego_r.pdb CModeSleepBed (0x34): Filter +0x1c, SleepAnimName +0x28, PRemoveAction +0x2c (as landed 0x0084B7C0,
// the three-argument overload). Shape: one-argument overload of that constructor; the counted pointer's inline ctor
// zeroes both words through the register VC already zeroed for the filter's null test.
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): the object binders below now use the PDB object names (Ego_r.pdb + FableWin.pdb
//   `dynamic initializer for '...'`, defining rows named by agentFAM09):
//   0x013BAFD4 DEFAULT_SLEEP_ANIM_NAME (anonymous namespace; initializer 0x0121F760), was g_defaultSleepAnimName.
// Shared headers (editor ED2, 2026-12-23): CModeBase, CCharString and CAnimFilterOfGroup from engine/, with the slots of the vtables; were local classes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#define FABLE_RETAIL_CMODEBASE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_DRAGONBASE_LIFETIME_PASS29
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
typedef CTCCreatureModeManager::CModeBase CModeBase;

class CCreatureActionBase;
struct SCountBlock;
#include "engine/CCountedPointer.h"

namespace { extern CCharString DEFAULT_SLEEP_ANIM_NAME; }   // 0x013BAFD4

namespace NCreatureMode {

class CModeSleepBed : public CModeBase { public:         // vtable 0x01275760
    CAnimFilterOfGroup                    Filter;          // +0x1c
    CCharString                           SleepAnimName;   // +0x28
    CCountedPointer<CCreatureActionBase>  PRemoveAction;   // +0x2c
public:
    virtual ~CModeSleepBed();                                                                 // slot 0  0x0084B820
    virtual unsigned long GetType() const;                                                     // slot 1  0x0084B800
    virtual void AnimUpdate(CAnimateThing &);                                                  // slot 2  0x008D6CB0
    virtual void FrameUpdate();                                                                // slot 3  0x008D6D40
    virtual const CAnimFilterBase &GetAnimFilter() const;                                      // slot 4  0x0084B810
public:

    CModeSleepBed(CThing& thing);
};

CModeSleepBed::CModeSleepBed(CThing& thing)
    : CModeBase(thing)
    , Filter("SLEEP_BED")
    , SleepAnimName(DEFAULT_SLEEP_ANIM_NAME)
{
}

}
