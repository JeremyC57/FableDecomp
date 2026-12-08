// NCreatureMode::CModeHoverNormal::CModeHoverNormal(CThing& thing) -- the CModeHoverBase base constructor 0x008EAC40 with the owner, this mode's vtable, then the
//   CAnimFilterOfGroup member Filter (+0x40) built from "HOVER" through an implicit CCharString temporary (string assigned, CRC of the source string stored)
// Leaf: ??0CModeHoverNormal@NCreatureMode@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00744040, 116 bytes, thiscall, `ret 4`; the CModeBully 0x0073F650 shape with the HoverBase base call and the
//   member at +0x40 (vtable 0x012687FC).
// Retail bytes:  mov eax,[esp+4] ; push esi ; push edi ; push eax ; mov esi,ecx ; call CModeHoverBase::CModeHoverBase ; push -1 ; push offset "HOVER" ; lea ecx,[esp+14h] ; mov dword ptr [esi],offset CModeHoverNormal::`vftable' ; call CCharString::CCharString(const char*, long) ; lea edi,[esi+0x44] ; mov ecx,edi ; mov dword ptr [esi+0x40],offset CAnimFilterOfGroup::`vftable' ; call CCharString::CCharString() ; lea ecx,[esp+0Ch] ; push ecx ; mov ecx,edi ; call CCharString::operator= ; mov eax,[esp+0Ch] ; test eax,eax ; jne C ; xor ecx,ecx ; mov eax,offset "" ; jmp D ; C: mov ecx,[eax+4] ; mov eax,[eax] ; D: push ecx ; mov edx,eax ; xor ecx,ecx ; call Calc ; lea ecx,[esp+0Ch] ; mov [esi+0x48],eax ; call CCharString::~CCharString ; pop edi ; mov eax,esi ; pop esi ; ret 4
// Identity: Ego_r.pdb 0x00756C70 + FableWin.pdb 0x024C04B0 ??0CModeHoverNormal@NCreatureMode@@QAE@AAVCThing@@@Z (user-declared public ctor taking CThing&); the
//   vtable it stores is RTTI .?AVCModeHoverNormal@NCreatureMode@@ (rtti_bases.tsv: direct base NCreatureMode::CModeHoverBase@0); its caller is
//   NCreatureMode::CModeHoverNormal::Alloc 0x00744250.
// Respell (agent BEH64, run uHN): was ??0CModeHoverNormal@@QAE@PAVCThing@@@Z (global namespace, CThing*; descriptive_names one-source:caller-binding) on the
//   stand-in base CBase_008eac40 (??0CBase_008eac40@@QAE@PAVCThing@@@Z) with local CCharString / CAnimFilterOfGroup / CCRC models; now the class in namespace
//   NCreatureMode over the shared engine/CTCCreatureModeManager.h (CModeBase) and engine/CAnimFilterOfGroup.h with its inline constructor (the BEH round-three
//   modeunits form, 0x0073F650), calling the base by its PDB spelling ??0CModeHoverBase@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r 0x009111A0 = 0x008EAC40's uHN self).
// CModeHoverBase: no engine header models it; declared here on the typed CModeBase view (FABLE_RETAIL_CMODEBASE_VIRTUALS, the SummonerSummon 0x008CC0B0
//   prelude) with its ctor, its CModeBase overrides (AnimUpdate / OnActivate / OnDeactivate / GetMovementSpeed, the landed 0x008EAC30 / 0x008EACB0 / 0x008EA9B0 /
//   0x008EA8A0 leaves) and its own protected virtuals (Ego_r / FableWin MBE spellings; slots 12 / 13 are _purecall in its vftable 0x01287D14); own members opaque
//   (the Filter member is at +0x40). Members: Ego_r.pdb CModeHoverNormal Filter +0x40. The emitted ??_7CModeHoverNormal@NCreatureMode@@6B@ has retail's 16 slots;
//   vtgate2 is OK but for slots 12 / 14, whose landed selves are not the PDB spellings (0x007440E0 ?GetName_STHOVER@global_Methods@@, 0x00744110 QAE where the
//   PDB has MBE; NAME_FIXES.tsv).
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
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/EAnimUpdateMode.h"
namespace NCreatureMode {
class CModeHoverBase : public CTCCreatureModeManager::CModeBase {
public:
    CModeHoverBase(CThing& thing);                                       // 0x008EAC40
    virtual ~CModeHoverBase();                                           // 0x00743D40 (FableWin ??1CModeHoverBase@NCreatureMode@@UAE@XZ; the ??_G copy calls it)
    virtual void AnimUpdate(CAnimateThing& animation);                   // slot 2, 0x008EAC30
    virtual void OnActivate();                                           // slot 5, 0x008EACB0
    virtual void OnDeactivate();                                         // slot 6, 0x008EA9B0
    virtual float GetMovementSpeed(const C3DVector& direction, const C3DVector& facing, EMovementType type) const;   // slot 7, 0x008EA8A0
protected:
    virtual CCharString GetAnimPrefix() const = 0;                       // slot 12 (_purecall in 0x01287D14)
    virtual EAnimUpdateMode GetAnimUpdateType() const = 0;               // slot 13 (_purecall)
    virtual CCharString GetEffectName() const;                           // slot 14, 0x00743DD0
    virtual CCharString GetEffectHelperPointName() const;                // slot 15, 0x00743DF0
private:
    unsigned char Members[0x40 - sizeof(CTCCreatureModeManager::CModeBase)];
};
class CModeHoverNormal : public CModeHoverBase {
public:
    CModeHoverNormal(CThing& thing);
    virtual unsigned long GetType() const;                               // 0x007440C0
    virtual const CAnimFilterBase& GetAnimFilter() const;                // 0x007440D0
protected:
    virtual CCharString GetAnimPrefix() const;                           // 0x007440E0
    virtual EAnimUpdateMode GetAnimUpdateType() const;                   // 0x00744100
    virtual CCharString GetEffectName() const;                           // 0x00744110
private:
    CAnimFilterOfGroup Filter;                                           // +0x40
};
CModeHoverNormal::CModeHoverNormal(CThing& thing)
    : CModeHoverBase(thing), Filter("HOVER")
{
}
}
