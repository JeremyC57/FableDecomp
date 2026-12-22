// CTCStealth::SetAsInDanger(const CThing& thing, NStealth::EDangerStatus status) -- record (or refresh) the danger status of a thing; for the main player's creature entering danger start the danger music and stop the rain; restart the in-danger cool-off timer
// Leaf: ?SetAsInDanger@CTCStealth@@QAEXABVCThing@@W4EDangerStatus@NStealth@@@Z
// Name fix (NF96 part 2, q11460): Ego_r.pdb 0x0075A860 + FableWin.pdb 0x02592690 ?SetAsInDanger@CTCStealth@@QAEXABVCThing@@W4EDangerStatus@NStealth@@@Z
//   (engine/CTCStealth.h declares it; the landed 0x00956C00 binds it so). The old row declared (const CThing*, long) and defined
//   ?SetAsInDanger@CTCStealth@@QAEXPBVCThing@@J@Z; the reference and the enum are the same bytes. The enumerators are Ego_d.pdb's
//   (LF_ENUM NStealth::EDangerStatus, engine/CTCStealth.h FABLE_RETAIL_NSTEALTH_EDANGERSTATUS). The class is engine/CTCStealth.h; HEAD had a local model.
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
// Thin rows of this unit: the two __find_if instances 0x007485F0 (iterator) and 0x00748690 (const_iterator), and IsDangerThing 0x00747450. Ego_r.pdb and FableWin.pdb place
//   SetAsInDanger and IsDangerThing in tc_stealth.obj; FableWin.pdb has both find_if instances there on one anonymous-namespace CFindDangerThing, which only one object can share.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_ISMAINPLAYER_OUTOFLINE
#define FABLE_RETAIL_CINITBASECLASS
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_ENVIRONMENT
#define FABLE_RETAIL_CWORLD_QUESTCOMPLETIONUI
#define FABLE_RETAIL_CSTEALTHDEF_SUBDEF
#define FABLE_RETAIL_NSTEALTH_EDANGERSTATUS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS_BODY
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCStealth.h"
#include "engine/CStealthDef.h"
#include "engine/CPlayer.h"
#include "engine/CMusicManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "stlport/fable_algorithm.h"
// engine/CEnvironment.h does not declare SetRainEnabled.
class CEnvironment { public:
    void SetRainEnabled(bool enabled);                  // 0x006B32B0
};
typedef std::pair<CIntelligentPointer<const CThing>, NStealth::CDangerStatus> CDangerEntry;   // an element of CTCStealth::DangerThings
inline NStealth::CDangerStatus::CDangerStatus(NStealth::EDangerStatus status) : DangerStatus(status), Timer(0) { }
namespace {
class CFindDangerThing {                                // FableWin.pdb ??0CFindDangerThing@?A0xae0dd725@@QAE@ABVCThing@@@Z
public:
    const CThing* Thing;
    CFindDangerThing(const CThing& thing) : Thing(&thing) { }
    bool operator()(const CDangerEntry& entry) const { return entry.first.Get() == Thing; }
};
}

void CTCStealth::SetAsInDanger(const CThing& thing, NStealth::EDangerStatus status)
{
    std::vector<CDangerEntry>::iterator entry = std::find_if(DangerThings.begin(), DangerThings.end(), CFindDangerThing(thing));
    if (entry == DangerThings.end())
        DangerThings.push_back(std::make_pair(&thing, NStealth::CDangerStatus(status)));
    else {
        entry->second = NStealth::CDangerStatus(status);
    }
    if (ParentThing->GetPlayer().IsMainPlayer() && ParentThing->GetType() == 2 && InDangerCoolOffTimer < 0) {
        GetWorld().GetMusicManager().EnableDangerMusic(true);
        GetWorld().GetEnvironment().SetRainEnabled(false);
    }
    InDangerCoolOffTimer = (long)(PDef.Get() ? PDef->DangerFeedbackHangtimeSeconds * CMainGameComponent::GetConstantFPS() : 1.0f);
}

bool CTCStealth::IsDangerThing(const CThing& thing) const
{
    std::vector<CDangerEntry>::const_iterator it = std::find_if(DangerThings.begin(), DangerThings.end(), CFindDangerThing(thing));
    return it != DangerThings.end();
}
