// CWorld::TeleportHeroToHSP(const CCharString& name) -- teleport the hero to the holy site whose ScriptName is name (false when no such site exists)
// Naming wave 35c (queue land0411j 0x00487B70): calls 0x00487B70 as CPlayer::GetPPlayerCharacterThing() const (Ego_r.pdb ?GetPPlayerCharacterThing@CPlayer@@QBEPAVCThing@@XZ; was GetPlayerCharacter).
// Leaf: ?TeleportHeroToHSP@CWorld@@QAE_NABVCCharString@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x004A0940, 416 bytes, `ret 4` (Ego_r.pdb ?TeleportHeroToHSP@CWorld@@QAE_NABVCCharString@@@Z).
//   Caller: the test-quest activation 0x0061ABFC (CTCBase::GetWorld().TeleportHeroToHSP(quest name)).
// Callees: CWorld::PeekThingManager (virtual slot 4, +0x10; 0x0049E1C0), the CWorld-TU copy of the holy-site copy
//   template 0x004ADCB0 (/Gr, hidden result in ecx; the same body as CPlayer's 0x0048D5C0), CCharString copy 0x0099EC30 /
//   dtor 0x0099EAE0, STLport __find_if 0x0048CC60 with bind2nd(ptr_fun(0x0048BC70), name), CThing::GetScriptThing 0x004C7E50,
//   CPlayerManager::GetMainPlayer 0x00449970 (CMainGameComponent::Get() 0x013B86A0 +0x1C), CPlayer::GetPPlayerCharacterThing() const
//   0x00487B70, CGameScriptInterface::EntityTeleportToThing (slot 472, +0x760; CWorld +0x38), ~CBaseClass 0x0099A2E0,
//   operator delete 0x00BFE9BC, free 0x00BFEA14.
// Shape: the landed CPlayer::LocateCharacterStartHolySite 0x00488B20 model (owner local before the vector, the inline
//   find_if / bind2nd / ptr_fun layers) with the STLport 4.6 std classes of this chunk's __find_if row 0x0048CC60 (same
//   callee symbol) and a same-TU noinline __find_if body (the tag homes in the dead `name` slot); CScriptThing
//   temporaries with the inline destructor of the landed CQ_HangingTreeEvilScript::CleanUp 0x00D6B720. The script
//   interface and the player manager are named locals read before the two GetScriptThing calls (retail loads both, and
//   the interface's vtable, ahead of the argument evaluation).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ISSAMESCRIPTNAME
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FOR_EACH_BODY
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS_BODY
#define FABLE_RETAIL_STLP_CONST_MEM_FUN1_PTR
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGHOLYSITE_ISPLAYERSTART
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_NSCRIPT
#include "fable_string.h"
#include "engine/CClass.h"
#include "engine/CThingHolySite.h"
#include "stlport/fable_algorithm.h"
#include "stlport/member_binders.h"
namespace {                                             // the shared class text; what it includes is included above
#include "engine/CFillListIfPlayerStart.h"
}
#include "engine/CCountedPointer.h"
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#include "engine/CScriptThing.h"
// Retail expands these at this row's sites (the local model had them inline or implicit): defined inline after the header.
inline CScriptThing::~CScriptThing() { }

class CPlayer {
public:
    CThing* GetPPlayerCharacterThing() const;    // 0x00487B70
};
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private:
public:
    unsigned char   _pad00[0x1c];
    CPlayerManager* PlayerManager;                 // +0x1C
};

// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#include "engine/CGameScriptInterface.h"

struct CThingListOwner {
    unsigned char _pad00[0x8c];
    std::list<CClass*> HolySites;                  // +0x8c
};
class CThingManager { public:
    unsigned char    _pad00[4];
    CThingListOwner* Owner;                        // +0x04
};

class CWorld {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual const CThingManager& PeekThingManager() const;   // slot 4 (+0x10) 0x0049E1C0
    unsigned char         _pad04[0x38 - 4];
    CGameScriptInterface* PGameScriptInterface_ptr;          // +0x38
    bool TeleportHeroToHSP(const CCharString& name);
};

bool CWorld::TeleportHeroToHSP(const CCharString& name)
{
    CThingListOwner* owner = PeekThingManager().Owner;
    std::vector<CThingHolySite*> sites;
    const std::list<CClass*>& holySites = owner->HolySites;
    std::for_each(holySites.begin(), holySites.end(), CFillListIfPlayerStart(sites));
    CThingHolySite** found = std::find_if(sites.begin(), sites.end(), std::bind2nd(std::mem_fun(&CThing::IsSameScriptName), name));
    if (found != sites.end()) {
        CGameScriptInterface* gsi = PGameScriptInterface_ptr;
        CPlayerManager* players = CMainGameComponent::Get()->PlayerManager;
        gsi->EntityTeleportToThing(players->GetMainPlayer().GetPPlayerCharacterThing()->GetScriptThing(),
                                   (*found)->GetScriptThing(), false);
        return true;
    }
    return false;
}