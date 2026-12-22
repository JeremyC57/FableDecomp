#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS_BODY
// CTCStealth::SetAsInDanger(const CThing& thing, NStealth::EDangerStatus status) -- record (or refresh) the danger status of a thing; for the main player's creature entering danger start the danger music and stop the rain; restart the in-danger cool-off timer
// Leaf: ??$__find_if@PAU?$pair@V?$CIntelligentPointer@$$CBVCThing@@@@VCDangerStatus@NStealth@@@std@@VCFindDangerThing@?A0x74a0c6bb@@@std@@YIPAU?$pair@V?$CIntelligentPointer@$$CBVCThing@@@@VCDangerStatus@NStealth@@@0@PAU10@0VCFindDangerThing@?A0x74a0c6bb@@ABUrandom_access_iterator_tag@0@@Z
// Name fix (NF96 part 2, q11460): Ego_r.pdb 0x0075A860 + FableWin.pdb 0x02592690 ?SetAsInDanger@CTCStealth@@QAEXABVCThing@@W4EDangerStatus@NStealth@@@Z
//   (engine/CTCStealth.h declares it; the landed 0x00956C00 binds it so). The old row declared (const CThing*, long) and defined
//   ?SetAsInDanger@CTCStealth@@QAEXPBVCThing@@J@Z; the reference and the enum are the same bytes. The enumerators are Ego_d.pdb's
//   (LF_ENUM NStealth::EDangerStatus, as engine/CTCStealth.h FABLE_RETAIL_NSTEALTH_EDANGERSTATUS); the class itself stays the row's local model.
// Naming wave 18: the global stand-in g_framesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00747B80, 238 bytes (`ret 8`).
// Callees: SGI __find_if over the danger list @ 0x007485F0 (__fastcall: first, last, the by-value thing predicate and the
// iterator tag by reference; compiled in this TU, see the body below), CBaseIntelligentPointer ctor
// @ 0x00A01B10 / SetPItem @ 0x00A01B90 / dtor @ 0x00A01C10 (the pair temporary's CIntelligentPointer<const CThing>, vtable
// 0x01237F1C), vector<pair<CIntelligentPointer<const CThing>, CDangerStatus> >::push_back @ 0x00749620, CThing::GetPlayer const
// @ 0x004C7A30, CPlayer::IsMainPlayer @ 0x00487520, CTCBase::GetWorld @ 0x00686A70 (twice), CMusicManager::EnableDangerMusic(bool)
// @ 0x006BDE50, CEnvironment::SetRainEnabled(bool) @ 0x006B32B0, __ftol2 @ 0x00BFEA70; CMainGameComponent::GetConstantFPS() @ 0x01375550.
// Layout: as the landed ClearDangerStatus 0x00747090 / SetAsRunningAwayFromCombat 0x007470E0 (PDef +0x1c, InDangerCoolOffTimer
// +0x34, DangerThings +0x38/+0x3c of 16-byte {CIntelligentPointer, Status, Timer}); CStealthDef DangerFeedbackHangtimeSeconds +0x40.
// Shape: a miss pushes a pair temporary (pointer built in place, then the status and a zero timer), a hit refreshes the
// entry in place; the cool-off timer is `(long)(PDef ? seconds * fps : 1.0f)` (its __ftol2 tail duplicated per arm).
//        The SGI __find_if instantiation is defined in this TU (noinline, its real unrolled body): with its body visible VC7.1
//        homes the empty iterator-tag temporary in the still-live `status` argument slot as retail; an extern declaration
//        puts it in the `thing` slot instead.
class CThing;
class CBaseObject;
namespace NStealth {
enum EDangerStatus { DANGER_STATUS_NULL=0, DANGER_STATUS_INVESTIGATING=1, DANGER_STATUS_CHASING=2, DANGER_STATUS_COMBAT=3, DANGER_STATUS_RANGED_COMBAT=4 };
}
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};
class CPlayer { public:
    bool IsMainPlayer() const;                          // 0x00487520
};
class CMusicManager { public:
    void EnableDangerMusic(bool enable);                // 0x006BDE50
};
class CEnvironment { public:
    void SetRainEnabled(bool enabled);                  // 0x006B32B0
};
class CWorld { public:
    unsigned char  _pad00[0x18];
    CEnvironment*  PEnvironment;                        // +0x18 scoped_ptr<CEnvironment>
    unsigned char  _pad1c[0x6c - 0x1c];
    CMusicManager* PMusicManager;                       // +0x6c CCountedPointer<CMusicManager> (object word)
};
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
struct CBaseIntelligentPointer {
    virtual void v00();
    CThing* m_pItem;                                    // +0x04
    CBaseIntelligentPointer();                          // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                         // 0x00A01C10
    CBaseObject* GetPItem() const;                           // 0x00A01B50
    void SetPItem(CBaseObject* item);                   // 0x00A01B90
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { public:   // vtable 0x01237F1C (const CThing)
    virtual void v00();
    CIntelligentPointer(T* item) : CBaseIntelligentPointer() { SetPItem((CBaseObject*)item); }
};
namespace NStealth {
class CDangerStatus {                                   // Ego_r.pdb, 8 bytes
public:
    EDangerStatus DangerStatus;                         // +0x00
    long Timer;                                         // +0x04
    CDangerStatus(EDangerStatus status) : DangerStatus(status), Timer(0) { }
};
}
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
typedef std::pair<CIntelligentPointer<const CThing>, NStealth::CDangerStatus> CDangerThing;
namespace {
class CFindDangerThing {                                // FableWin.pdb ??0CFindDangerThing@?A0xae0dd725@@QAE@ABVCThing@@@Z
public:
    const CThing* Thing;
    CFindDangerThing(const CThing& thing) : Thing(&thing) { }
    bool operator()(const CDangerThing& entry) const { return ((CThing*)entry.first.GetPItem()) == Thing; }
};
}
class CStealthDef { public:
    unsigned char _pad[0x40];
    float DangerFeedbackHangtimeSeconds;                // +0x40
};
class CTCBase
{
protected:
    CWorld& GetWorld() const;   // 0x00686A70
};

class CTCStealth : public CTCBase { public:
    void*         __vftable;                            // +0x00
    CThing*       ParentThing;                          // +0x04
    bool          ToBeRemoved;                          // +0x08
    bool          IsInGlobalUpdateTCs;                  // +0x09
    unsigned char _pad0a[2];
    bool          Viewable;                             // +0x0c
    bool          Smellable;                            // +0x0d
    bool          Hearable;                             // +0x0e
    bool          Sneaking;                             // +0x0f
    bool          SneakingToggleSet;                    // +0x10
    float         DistanceCanBeHeardFrom;               // +0x14
    float         MaxSneakingSpeed;                     // +0x18
    CStealthDef*  PDef;                                 // +0x1c CDefPointer<CStealthDef const>
    long          FrameStartedWalking;                  // +0x20
    long          FrameStartedSneakingAndMoving;        // +0x24
    long          SneakingAndMovingDeedHandle;          // +0x28
    long          ActionPermittedToSneakID;             // +0x2c
    long          RunningAwayFromCombatTimer;           // +0x30
    long          InDangerCoolOffTimer;                 // +0x34
    std::vector<CDangerThing> DangerThings;                    // +0x38
    void SetAsInDanger(const CThing& thing, NStealth::EDangerStatus status);
};

void CTCStealth::SetAsInDanger(const CThing& thing, NStealth::EDangerStatus status)
{
    std::vector<CDangerThing>::iterator entry = std::find_if(DangerThings.begin(), DangerThings.end(), CFindDangerThing(thing));
    if (entry == DangerThings.end())
        DangerThings.push_back(std::make_pair(&thing, NStealth::CDangerStatus(status)));
    else {
        entry->second = NStealth::CDangerStatus(status);
    }
    if (ParentThing->GetPlayer().IsMainPlayer() && ParentThing->GetType() == 2 && InDangerCoolOffTimer < 0) {
        CWorld* world = (&GetWorld());
        world->PMusicManager->EnableDangerMusic(true);
        CWorld* world2 = (&GetWorld());
        world2->PEnvironment->SetRainEnabled(false);
    }
    InDangerCoolOffTimer = (long)(PDef ? PDef->DangerFeedbackHangtimeSeconds * CMainGameComponent::GetConstantFPS() : 1.0f);
}