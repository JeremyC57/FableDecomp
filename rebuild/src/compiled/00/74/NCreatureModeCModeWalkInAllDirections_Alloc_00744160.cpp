// NCreatureMode::CModeWalkInAllDirections::Alloc(CThing& thing) -- the mode registry factory: a new CModeWalkInAllDirections for `thing` (operator new(0x44)
//   0x00BFEA1A, null-checked), its inline constructor expanded: the CModeHoverBase base constructor 0x008EAC40, this mode's vtable 0x012687AC, the
//   CAnimFilterNoGroup member Filter (+0x40, vtable 0x0122FFDC); returned as its CTCCreatureModeManager::CModeBase
// Leaf: ?Alloc@CModeWalkInAllDirections@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00744160, 51 bytes: push esi ; push edi ; push 0x44 ; mov edi,ecx ; call operator new ; mov esi,eax ; add esp,4 ;
//   test esi,esi ; je N ; push edi ; mov ecx,esi ; call CModeHoverBase::CModeHoverBase(CThing&) ; mov [esi],vftable ; pop edi ; mov [esi+40h],
//   CAnimFilterNoGroup::vftable ; mov eax,esi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Identity: Ego_r.pdb 0x00756DA0 + FableWin.pdb 0x024C07D0 ?Alloc@CModeWalkInAllDirections@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z
//   (public static __fastcall), referenced by the mode registry CTCCreatureModeManager::RegisterModes 0x0073B130 (landed, binding line). The ctor
//   ??0CModeWalkInAllDirections@NCreatureMode@@QAE@AAVCThing@@@Z (FableWin 0x024C0860, one PDB) is inline here; retail's out-of-line copy is 0x00743DB0 (no row).
// Model: no shared header for CModeWalkInAllDirections / CModeHoverBase; both declared here on the typed CModeBase view (FABLE_RETAIL_CMODEBASE_VIRTUALS, the
//   uHN 0x00744040 CModeHoverBase declaration plus its out-of-line destructor 0x00743D40), members: Ego_r.pdb CModeWalkInAllDirections Filter +0x40
//   (CAnimFilterNoGroup, engine/CAnimFilterNoGroup.h, FABLE_RETAIL_CANIMFILTER). Virtuals as the landed slot rows spell them: GetType 0x00743E10,
//   GetAnimFilter 0x00743E20, GetAnimPrefix 0x00743E30, GetAnimUpdateType 0x00743E50 (Ego_r / FableWin MBE spellings for the protected two).
// Unit (agent BEH64): lands with or after uHN (0x008EAC40's PDB self).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CANIMFILTER
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterNoGroup.h"
#include "engine/EAnimUpdateMode.h"
namespace NCreatureMode {
class CModeHoverBase : public CTCCreatureModeManager::CModeBase {
public:
    CModeHoverBase(CThing& thing);                                       // 0x008EAC40
    virtual ~CModeHoverBase();                                           // 0x00743D40
    virtual void AnimUpdate(CAnimateThing& animation);                   // slot 2, 0x008EAC30
    virtual void OnActivate();                                           // slot 5, 0x008EACB0
    virtual void OnDeactivate();                                         // slot 6, 0x008EA9B0
    virtual float GetMovementSpeed(const C3DVector& direction, const C3DVector& facing, EMovementType type) const;   // slot 7, 0x008EA8A0
protected:
    virtual CCharString GetAnimPrefix() const = 0;                       // slot 12
    virtual EAnimUpdateMode GetAnimUpdateType() const = 0;               // slot 13
    virtual CCharString GetEffectName() const;                           // slot 14, 0x00743DD0
    virtual CCharString GetEffectHelperPointName() const;                // slot 15, 0x00743DF0
private:
    unsigned char Members[0x40 - sizeof(CTCCreatureModeManager::CModeBase)];
};
class CModeWalkInAllDirections : public CModeHoverBase {
public:
    CModeWalkInAllDirections(CThing& thing) : CModeHoverBase(thing) { }
    virtual unsigned long GetType() const;                               // 0x00743E10
    virtual const CAnimFilterBase& GetAnimFilter() const;                // 0x00743E20
    static CTCCreatureModeManager::CModeBase* __fastcall Alloc(CThing& thing);
protected:
    virtual CCharString GetAnimPrefix() const;                           // 0x00743E30
    virtual EAnimUpdateMode GetAnimUpdateType() const;                   // 0x00743E50
private:
    CAnimFilterNoGroup Filter;                                           // +0x40
};
CTCCreatureModeManager::CModeBase* __fastcall CModeWalkInAllDirections::Alloc(CThing& thing)
{
    return new CModeWalkInAllDirections(thing);
}
}