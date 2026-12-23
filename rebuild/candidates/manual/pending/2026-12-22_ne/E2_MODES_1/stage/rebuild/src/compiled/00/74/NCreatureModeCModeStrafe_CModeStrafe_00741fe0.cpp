// NCreatureMode::CModeStrafe::CModeStrafe(CThing*, bool) -- CModeBase(thing), empty strafe anim name, an empty-group filter, no active weapon, one aiming frame, four empty projectile-anim pointers
// Leaf: ??0CModeStrafe@NCreatureMode@@QAE@AAVCThing@@_N@Z
// NF539 (2026-11-30; item 4, NF533-1 screen): the self ??0CModeStrafe@NCreatureMode@@QAE@PAVCThing@@_N@Z respelled to the PDB spelling ??0CModeStrafe@NCreatureMode@@QAE@AAVCThing@@_N@Z (the one the
//   table binds here; no engine header declares the CModeStrafe ctor). R489-3: the parameter is never null-tested, reassigned or indexed; the same pushed address.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members Object->Data, Count->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00741FE0, 185 bytes (`ret 8`). Vtable 0x01268588 (NCreatureMode::CModeStrafe).
// Callees: CModeBase::CModeBase(CThing&) 0x0073EAC0; CCharString(const char*, long) 0x0099EBF0 (twice, literal ""),
// CCharString() 0x0099E4B0, operator= 0x0099EFB0, ~CCharString 0x0099EAE0; CRC 0x004014A0.
// Layout (PDB 0x70, matches retail): CModeBase 0x1c, AnimMovementDistance +0x1c, StrafeAnimName +0x20, AnimIndex +0x24,
// LastUsable +0x28, Filter +0x2c, ActiveWeapon +0x38, AimingNumFrames +0x3c, AimingCenterFrame +0x40, RumbleParam +0x44,
// PullBackAmount +0x48, ForceAnimNoBlendIn +0x4c, PAnimProjectileAim +0x50, PAnimProjectileBuildUp +0x58,
// PAnimProjectilePullBack +0x60, PAnimStrafeUpperBody +0x68 (CCountedPointer<NAnimationEntryBodge::CAnimEntryLite>).
// Shape: init list in declaration order; the zero words (distance, counted pointers) share the edi the CRC test uses.
class CThing;
class CThingCreatureBase;
class CBaseObject;

class CCharStringData { public:
    const char*   m_pData;                 // +0  (CBasicString<char>::PData)
    unsigned long m_length;                // +4  (StringLength)
};

class CCharString { public:
    CCharStringData* m_pData;
    CCharString();                         // 0x0099E4B0
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                        // 0x0099EAE0
    const CCharString& operator=(const CCharString& other);   // 0x0099EFB0
    unsigned long GetLength() const { return m_pData == 0 ? 0 : m_pData->m_length; }
    const char* GetPString() const { return m_pData == 0 ? "" : m_pData->m_pData; }
};

class CCRC {
public:
    static unsigned long __fastcall Calc(unsigned long, const void*, unsigned long);   // 0x004014A0
};   // 0x004014A0: CRC

class C3DVector;
class CAnimFilterBase;
class CAnimateThing;
class CAnimationEntry;
enum EMovementType;
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27   // its deleting destructor as 0x0041CCE4
#include "engine/CAnimFilterBase.h"
class CAnimFilterOfGroup : public CAnimFilterBase { public:                // vtable 0x01267568
public:
    virtual bool operator()(const CAnimationEntry &) const;                                    // slot 0  0x0073E940
    virtual CAnimFilterBase *Clone() const;                                                    // slot 1  0x0073E9A0
    // slot 2: the implicit destructor, 0x0073E970
public:

    CCharString   Group;                   // +4
    unsigned long GroupCRC;                // +8
    CAnimFilterOfGroup(const CCharString& group)
        : Group()
    {
        Group = group;
        GroupCRC = CCRC::Calc(0, group.GetPString(), group.GetLength());
    }
};

// Shared header (editor ED2, 2026-12-23): CModeBase from engine/CTCCreatureModeManager.h, with the slots of the vtables; was a local class. The local
// CCharString stays: retail reads the literal "" (0x0122D70E) and NullChar (0x0129AAF4) here, and the row's own proof names both by the literal.
#define FABLE_RETAIL_CMODEBASE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#include "engine/CTCCreatureModeManager.h"
typedef CTCCreatureModeManager::CModeBase CModeBase;

#include "engine/CCountedPointer.h"

namespace NAnimationEntryBodge { class CAnimEntryLite; }

namespace NCreatureMode {

struct CModeStrafe : CModeBase {           // vtable 0x01268588
    float              AnimMovementDistance;   // +0x1c
    CCharString        StrafeAnimName;         // +0x20
    long               AnimIndex;              // +0x24
    bool               LastUsable;             // +0x28
    CAnimFilterOfGroup Filter;                 // +0x2c
    long               ActiveWeapon;           // +0x38
    long               AimingNumFrames;        // +0x3c
    long               AimingCenterFrame;      // +0x40
    float              RumbleParam;            // +0x44
    float              PullBackAmount;         // +0x48
    bool               ForceAnimNoBlendIn;     // +0x4c
    CCountedPointer<NAnimationEntryBodge::CAnimEntryLite> PAnimProjectileAim;       // +0x50
    CCountedPointer<NAnimationEntryBodge::CAnimEntryLite> PAnimProjectileBuildUp;   // +0x58
    CCountedPointer<NAnimationEntryBodge::CAnimEntryLite> PAnimProjectilePullBack;  // +0x60
    CCountedPointer<NAnimationEntryBodge::CAnimEntryLite> PAnimStrafeUpperBody;     // +0x68
public:
    virtual ~CModeStrafe();                                                                   // slot 0  0x007420C0
    virtual unsigned long GetType() const;                                                     // slot 1  0x007420A0
    virtual void AnimUpdate(CAnimateThing &);                                                  // slot 2  0x008E9B70
    virtual void FrameUpdate();                                                                // slot 3  0x008EA220
    virtual const CAnimFilterBase &GetAnimFilter() const;                                      // slot 4  0x007420B0
    virtual void OnActivate();                                                                 // slot 5  0x008E9A30
    virtual void OnDeactivate();                                                               // slot 6  0x008E9B60
    virtual float GetMovementSpeed(const C3DVector &, const C3DVector &, EMovementType) const; // slot 7  0x008E9110
public:

    CModeStrafe(CThing& thing, bool forceAnimNoBlendIn);
};

CModeStrafe::CModeStrafe(CThing& thing, bool forceAnimNoBlendIn)
    : CModeBase(thing)
    , AnimMovementDistance(0.0f)
    , StrafeAnimName("")
    , LastUsable(true)
    , Filter("")
    , ActiveWeapon(-1)
    , AimingNumFrames(1)
    , ForceAnimNoBlendIn(forceAnimNoBlendIn)
{
}

}
