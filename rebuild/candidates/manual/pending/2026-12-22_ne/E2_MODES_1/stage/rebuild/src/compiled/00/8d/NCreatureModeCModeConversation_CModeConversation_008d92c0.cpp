// NCreatureMode::CModeConversation::CModeConversation(CThing*, EConversationAttitude) -- conversation mode with an explicit attitude; the owner's CTCTalk attitude becomes current and re-targets the filter when it differs from the initial one
// Leaf: ??0CModeConversation@NCreatureMode@@QAE@AAVCThing@@W4EConversationAttitude@@@Z
// Name fix (PLAN3 S2_08, Ego_r.pdb + FableWin.pdb): EConversationAttitude is the PDB enum (MS forward enum, int-sized; was `typedef long`),
//   so CTCTalk::GetAttitude 0x006E3180 binds ?GetAttitude@CTCTalk@@QBE?AW4EConversationAttitude@@XZ, and GetAnimGroupName 0x004CD9C0 is the
//   static __fastcall member ?GetAnimGroupName@CConversationAttitude@@SIABVCCharString@@W4EConversationAttitude@@@Z (was a free function).
//   The self is ??0CModeConversation@NCreatureMode@@QAE@AAVCThing@@W4EConversationAttitude@@@Z (the thing by reference), as 0x00717710 binds it.
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D92C0, 144 bytes (padding included).
// Shape: CModeBase ctor (0x0073EAC0), vtable 0x01285990, CurrentAttitude (+0x1c) = InitialAttitude
// (+0x20) = attitude (one register), the out-of-line CAnimFilterOfGroup ctor (0x0073E8F0) over
// CConversationAttitude::GetAnimGroupName(attitude) (0x004CD9C0), ResetIdleAnim = true. Body: when the owner has interface 15
// (CTCTalk, inlined out-parameter GetInterface, LowerBound 0x004365B0) its GetAttitude (0x006E3180)
// becomes CurrentAttitude, and if InitialAttitude differs (`cmp [esi+20h],eax`: the member is the
// left operand) the filter is re-targeted (0x0073DFF0). Unlike the one-argument twin @ 0x008D9220 the
// stores go to CurrentAttitude only. Field names from the PDB (CModeConversation, 52 bytes).
class CCharString;
class CTCBase;

enum EConversationAttitude;                    // MS forward enum (int-sized), the PDB type

#define FABLE_RETAIL_CCONVERSATIONATTITUDE_GETANIMGROUPNAME
#include "engine/CConversationAttitude.h"

#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CTCTalk { public:
    EConversationAttitude GetAttitude() const;     // 0x006E3180
};

#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27   // its deleting destructor as 0x0041CCE4
#include "engine/CAnimFilterBase.h"
class CAnimFilterOfGroup : public CAnimFilterBase { public:                  // vtable 0x01267568
    virtual bool operator()(const CAnimationEntry &) const;                                    // slot 0  0x0073E940
    virtual CAnimFilterBase *Clone() const;                                                    // slot 1  0x0073E9A0
    virtual ~CAnimFilterOfGroup();                                                             // slot 2  0x0073E970, calls 0x00739DB0
    void* Group;                             // +4 CCharString
    unsigned long GroupCRC;                  // +8
    CAnimFilterOfGroup(const CCharString& group);   // 0x0073E8F0
    void SetCurrentGroupName(const CCharString& group);        // 0x0073DFF0
};

#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CMODEBASE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#include "engine/CTCCreatureModeManager.h"
typedef CTCCreatureModeManager::CModeBase CModeBase;

namespace NCreatureMode {

struct CModeConversation : CModeBase {
    EConversationAttitude CurrentAttitude;   // +0x1c
    EConversationAttitude InitialAttitude;   // +0x20
    CAnimFilterOfGroup Filter;               // +0x24
    bool ResetIdleAnim;                      // +0x30
public:
    // slot 0: the implicit destructor, 0x008E39D0
    virtual unsigned long GetType() const;                                                     // slot 1  0x008E39B0
    virtual void AnimUpdate(CAnimateThing &);                                                  // slot 2  0x008D6DA0
    virtual void FrameUpdate();                                                                // slot 3  0x008D9350
    virtual const CAnimFilterBase &GetAnimFilter() const;                                      // slot 4  0x008E39C0
    virtual void OnDeactivate();                                                               // slot 6  0x008D93C0
public:

    CModeConversation(CThing& thing, EConversationAttitude attitude);
};

CModeConversation::CModeConversation(CThing& thing, EConversationAttitude attitude)
    : CModeBase(thing)
    , CurrentAttitude(attitude)
    , InitialAttitude(attitude)
    , Filter(CConversationAttitude::GetAnimGroupName(attitude))
    , ResetIdleAnim(true)
{
    const CTCTalk* talk;
    if (ParentThing.PeekTC(TCI_TALK, &talk)) {
        EConversationAttitude current = talk->GetAttitude();
        CurrentAttitude = current;
        if (InitialAttitude != current)
            Filter.SetCurrentGroupName(CConversationAttitude::GetAnimGroupName(current));
    }
}

}
