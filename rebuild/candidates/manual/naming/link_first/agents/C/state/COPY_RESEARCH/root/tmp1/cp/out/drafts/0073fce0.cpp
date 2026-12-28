// NCreatureMode::CModeCarryingGoodsStand::CModeCarryingGoodsStand(CThing& thing) -- the CModeStandBase base constructor with the owner, this mode's vtable, then
//   the CAnimFilterOfGroup member Filter (+0x68) built from "CARRYING_GOODS" through an implicit CCharString temporary (string assigned, CRC of the source string stored)
// Leaf: ??0CModeCarryingGoodsStand@NCreatureMode@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073FCE0, 116 bytes, thiscall, `ret 4`; the same bytes as the landed CModeBully ctor 0x0073F650 (and
//   CModeCarryingPlateStand 0x0073FC10) but for the string literal and the vtable 0x01267AE8.
// Retail bytes:  mov eax,[esp+4] ; push esi ; push edi ; push eax ; mov esi,ecx ; call CModeStandBase::CModeStandBase ; push -1 ; push offset "CARRYING_GOODS" ; lea ecx,[esp+14h] ; mov dword ptr [esi],offset CModeCarryingGoodsStand::`vftable' ; call CCharString::CCharString(const char*, long) ; lea edi,[esi+0x6c] ; mov ecx,edi ; mov dword ptr [esi+0x68],offset CAnimFilterOfGroup::`vftable' ; call CCharString::CCharString() ; lea ecx,[esp+0Ch] ; push ecx ; mov ecx,edi ; call CCharString::operator= ; mov eax,[esp+0Ch] ; test eax,eax ; jne C ; xor ecx,ecx ; mov eax,offset "" ; jmp D ; C: mov ecx,[eax+4] ; mov eax,[eax] ; D: push ecx ; mov edx,eax ; xor ecx,ecx ; call Calc ; lea ecx,[esp+0Ch] ; mov [esi+0x70],eax ; call CCharString::~CCharString ; pop edi ; mov eax,esi ; pop esi ; ret 4
// Identity: Ego_r.pdb 0x00526AD0 + FableWin.pdb 0x01DD6440 ??0CModeCarryingGoodsStand@NCreatureMode@@QAE@AAVCThing@@@Z (user-declared public ctor taking CThing&);
//   the vtable it stores is RTTI .?AVCModeCarryingGoodsStand@NCreatureMode@@ (rtti_bases.tsv: direct base CModeStandBase@0, not CModeCarryingStandBase as
//   CModeCarryingPlateStand); its callers are NCreatureMode::CModeCarryingGoodsStand::Alloc 0x00742710 and CCreatureAction_PickUpGoods::PerformAction 0x00848730.
// Respell (agent BEH64, run uCG): was ??0CModeCarryingGoodsStand@@QAE@PAVCThing@@@Z (global namespace, CThing*; descriptive_names one-source:caller-binding) on the
//   stand-in base CBase_00861e00 with local CCharString / CAnimFilterOfGroup / CCRC models; now the class in namespace NCreatureMode over the shared
//   engine/CModeStandBase.h (??0CModeStandBase@@QAE@AAVCThing@@@Z 0x00861E00) and engine/CAnimFilterOfGroup.h with its inline constructor, the BEH round-three
//   modeunits form (0x0073F650 CModeBully).
// Members: Ego_r.pdb CAnimFilterOfGroup Filter +0x68 (the landed GetAnimFilter 0x0073FD70 reads it; members after it, which the ctor does not touch, are not
//   modelled). Virtuals declared as the landed sibling rows spell them: GetType 0x0073FD60, GetAnimFilter 0x0073FD70.
// Vtable model: the typed CModeBase view (FABLE_RETAIL_CMODEBASE_VIRTUALS: the 12 CModeBase slots) with CModeStandBase's overrides (PASS22_VTABLE AnimUpdate /
//   GetMovementSpeed / IsAllowingPlayerSpecialMovementMoves, ACTIVATE, DEACTIVATE), the SummonerSummon 0x008CC0B0 prelude, so the emitted
//   ??_7CModeCarryingGoodsStand@NCreatureMode@@6B@ matches retail 0x01267AE8 in all 12 slots (vtgate2 OK; the flat CModeStandBase view put
//   GetAnimFilter in slot 2, as the landed CModeCarryingPlateStand 0x0073FC10 still does). The ctor bytes are the same under either view.
// TU: this object emits ??_7CModeCarryingGoodsStand@NCreatureMode@@6B@ (0x01267AE8) and its slot-0 ??_GCModeCarryingGoodsStand@NCreatureMode@@UAEPAXI@Z (0x0073FD80,
//   the thin row that includes this file).
// Shape: the member initialiser's implicit const char* -> CCharString conversion (the temporary is re-addressed with lea).
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27    // the deleting destructor of CAnimFilterBase 0x0041CCE4 is a size copy in Fable.exe
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CModeStandBase.h"
namespace NCreatureMode {
class CModeCarryingGoodsStand : public CModeStandBase {
public:
    CModeCarryingGoodsStand(CThing& thing);
    virtual unsigned long GetType() const;                               // 0x0073FD60
    virtual const CAnimFilterBase& GetAnimFilter() const;                // 0x0073FD70
private:
    CAnimFilterOfGroup Filter;                                           // +0x68
};
CModeCarryingGoodsStand::CModeCarryingGoodsStand(CThing& thing)
    : CModeStandBase(thing), Filter("CARRYING_GOODS")
{
}
}
