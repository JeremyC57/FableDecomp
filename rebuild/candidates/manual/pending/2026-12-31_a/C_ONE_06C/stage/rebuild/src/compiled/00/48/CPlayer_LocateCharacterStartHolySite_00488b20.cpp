// CPlayer::LocateCharacterStartHolySite(CThing** site) -- picks the holy site the character starts at: the one script-named by the start holy site name when no respawn point is set, else the site nearest the respawn position
// Leaf: ?LocateCharacterStartHolySite@CPlayer@@ABE_NPAPBVCThingHolySite@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00488B20, 494 bytes, `ret 4`.
// Callees: the /Gr (__fastcall) template copy 0x0048D5C0 (hidden result in ecx; copies the list's things whose +0xD4 flag
//   is set onto back_inserter(sites)), CWideString::ToCharString 0x0099B2C0 / GetAsCharArray() 0x0099AF10 on the
//   global 0x013B866C (the start holy site name), CCharString copy 0x0099EC30 / default 0x0099E4B0 / dtor 0x0099EAE0 /
//   Format 0x0099F1F0 ("*** WARNING : failed to find a holy site with ScriptName %S" 0x01238074), SGI __find_if 0x0048CC60
//   (/Gr: first ecx, last edx, the binder by value, the iterator tag), the bound predicate 0x0048BC70
//   (`bool __fastcall(CThing*, CCharString)`: strcmp of the thing's ScriptName +0x74), CThing::GetPos 0x004C73D0,
//   free 0x00BFEA14 (vector storage).
// Shape: vector<CThing*> sites filled from ThingManager(+0x20)->(+4)->list(+0x8c); without a respawn point (RespawnInfo
//   +0xE8 pos, +0xF4 flag) find_if(bind2nd(ptr_fun(fn), CCharString(name))) through an inline find_if wrapper (the binder is
//   built in the frame then copied); not found -> warning text formatted and the respawn position zeroed; then the site
//   nearest the respawn position (MagSquared, start 1e10f). The owner pointer is a named local declared BEFORE the vector.
// Shape (__find_if): the STLport std::__find_if instantiation is defined in this TU (noinline, /Gr, real four-way unrolled body +
//   remainder switch, tag by const reference) as retail compiled it in the caller's TU; with the body visible VC7.1 homes
//   the iterator-tag temporary in the live `site` argument slot and pushes its address, as retail. find_if, bind2nd and
//   ptr_fun are the STLport inline layers (the binder's operator() copies the bound name per call).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_SPRINTF
#define FABLE_RETAIL_CWIDESTRING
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
#include "fable_string.h"
#include "engine/CClass.h"
#include "engine/CFillListIfPlayerStart.h"
#include "stlport/fable_algorithm.h"
#include "stlport/member_binders.h"
extern CWideString GForceStartingHolySite;         // 0x013B866C (the character start holy site name)
struct CThingListOwner {
    unsigned char _pad00[0x8c];
    std::list<CClass*> HolySites;                  // +0x8c
};
class CThingManager { public:
    unsigned char    _pad00[4];
    CThingListOwner* Owner;                        // +0x04
};
class CPlayer { public:
    unsigned char  _pad00[0x20];
    CThingManager* ThingManager;                   // +0x20
    unsigned char  _pad24[0xe8 - 0x24];
    mutable C3DVector RespawnPos;                  // +0xe8 (CThingRespawnInfo; written by the const LocateCharacterStartHolySite, PDB ABE)
    bool           RespawnValid;                   // +0xf4
private:
    bool LocateCharacterStartHolySite(const CThingHolySite** site) const;
public:
};

// Naming (N3 S1_SIG4): Ego_r + FableWin ?LocateCharacterStartHolySite@CPlayer@@ABE_NPAPBVCThingHolySite@@@Z (private const; the holy sites
// are read as the CThing each one starts with).
bool CPlayer::LocateCharacterStartHolySite(const CThingHolySite** site) const
{
    CThingListOwner* owner = ThingManager->Owner;
    std::vector<CThingHolySite*> sites;
    const std::list<CClass*>& holySites = owner->HolySites;
    std::for_each(holySites.begin(), holySites.end(), CFillListIfPlayerStart(sites));
    if (!RespawnValid) {
        CThingHolySite** found = std::find_if(sites.begin(), sites.end(), std::bind2nd(std::mem_fun(&CThing::IsSameScriptName), GForceStartingHolySite.ToCharString()));
        if (found != sites.end()) {
            *site = *found;
            return true;
        }
        CCharString message;
        message.Sprintf("*** WARNING : failed to find a holy site with ScriptName %S", GForceStartingHolySite.GetAsCharArray());
        RespawnPos = C3DVector(0.0f, 0.0f, 0.0f);
    }
    CThingHolySite* best = 0;
    float bestDistance = 1e10f;
    for (CThingHolySite** it = sites.begin(); it != sites.end(); ++it) {
        CThingHolySite* thing = *it;
        float distance = (thing->GetPos() - RespawnPos).GetSquaredMagnitude();
        if (distance < bestDistance) {
            bestDistance = distance;
            best = thing;
        }
    }
    if (best) {
        *site = best;
        return true;
    }
    return false;
}