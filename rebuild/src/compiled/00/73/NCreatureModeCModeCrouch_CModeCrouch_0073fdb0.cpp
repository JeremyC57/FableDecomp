// NCreatureMode::CModeCrouch::CModeCrouch(CThing&) -- mode ctor over CModeBase: crouch animation name at +0x1c, two-group CAnimFilterOf2Groups at +0x20
// Leaf: ??0CModeCrouch@NCreatureMode@@QAE@AAVCThing@@@Z
// Respell (agent BEH57, 2026-12-07, R56-3): the made-up self ??0CModeCrouch@NCreatureMode@@QAE@PAVCThing@@@Z (CThing*) is the PDB
//   ??0CModeCrouch@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r + FableWin; CThing&): the parameter only, the base is still given the same pointer. Narrow
//   port on R37-2 / R51-C terms (local models unchanged; strict headers fail as at HEAD). Same bytes.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073FDB0, 144 bytes (padding included).
// Shape: CModeBase ctor (0x0073EAC0, 0x1c bytes), vtable 0x01267B34 (rtti NCreatureMode::CModeCrouch),
// the CCharString member at +0x1c built straight from the literal @ 0x01258F14 (0x0099EBF0), then the
// CAnimFilterOf2Groups member at +0x20 (vtable 0x01267578, inline ctor as landed at 0x0073E9D0: both
// strings default-constructed (0x0099E4B0) then SetGroups(a, b) @ 0x0073E040). Its two CCharString
// arguments are implicit conversion temporaries built right to left: the second (literal 0x0122D70E)
// in the frame word reserved by `push ecx`, the first (literal 0x01267B28) in the dead `thing`
// argument slot; destroyed first-argument first (0x0099EAE0).
// Shared headers (editor ED2, 2026-12-23): CModeBase and CCharString from engine/, with the slots of the vtables; were local classes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#define FABLE_RETAIL_CMODEBASE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
typedef CTCCreatureModeManager::CModeBase CModeBase;
#include "engine/CAnimFilterBase.h"

class CAnimFilterOf2Groups : public CAnimFilterBase { public:    // vtable 0x01267578
public:
    virtual bool operator()(const CAnimationEntry &) const;                                    // slot 0  0x0073EA00
    virtual CAnimFilterBase *Clone() const;                                                    // slot 1  0x0073EA70
    // slot 2: the implicit destructor, 0x0073EA40
public:
    CCharString m_groupA;                  // +0x4
    CCharString m_groupB;                  // +0x8
    CAnimFilterOf2Groups(const CCharString& groupA, const CCharString& groupB)
        : m_groupA()
        , m_groupB()
    {
        SetCurrentGroupNames(groupA, groupB);
    }
    void SetCurrentGroupNames(const CCharString& groupA, const CCharString& groupB);   // 0x0073E040 (FableWin; NF292, was SetGroups)
};

namespace NCreatureMode {

class CModeCrouch : public CModeBase { public:
    CCharString m_animName;                // +0x1c
    CAnimFilterOf2Groups m_filter;         // +0x20
public:
    // slot 0: the implicit destructor, 0x0073FE70
    virtual unsigned long GetType() const;                                                     // slot 1  0x0073FE40
    virtual void AnimUpdate(CAnimateThing &);                                                  // slot 2  0x008D8B00
    virtual const CAnimFilterBase &GetAnimFilter() const;                                      // slot 4  0x0073FE50
    virtual void OnActivate();                                                                 // slot 5  0x008D89C0
    virtual void OnDeactivate();                                                               // slot 6  0x008D8AB0
    virtual bool IsRemoveOnDeactivate() const;                                                 // slot 11  0x0073FE60
public:

    CModeCrouch(CThing& thing);
};

CModeCrouch::CModeCrouch(CThing& thing)
    : CModeBase(thing)
    , m_animName("ST_SNEAK")                 // literal @ 0x01258F14 (masked)
    , m_filter("CROUCH", "")         // literals @ 0x01267B28 / 0x0122D70E (masked)
{
}

}
