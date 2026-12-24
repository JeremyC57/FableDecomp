// NCreatureMode::CModeUnderground::CModeUnderground(CThing& thing) -- the CModeStandBase base constructor with the owner, this mode's vtable, then the CAnimFilterOfGroup
//   member Filter (+0x68) built from "UNDERGROUND" through an implicit CCharString temporary (string assigned, CRC of the source string stored)
// Leaf: ??0CModeUnderground@NCreatureMode@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00740750, 116 bytes, thiscall, `ret 4`.
// Retail bytes:  mov eax,[esp+4] ; push esi ; push edi ; push eax ; mov esi,ecx ; call CBase_00861e00::CBase_00861e00 ; push -1 ; push offset "UNDERGROUND" ; lea ecx,[esp+14h] ; mov dword ptr [esi],offset CModeUnderground::`vftable' ; call CCharString::CCharString(const char*, long) ; lea edi,[esi+0x6c] ; mov ecx,edi ; mov dword ptr [esi+0x68],offset CAnimFilterOfGroup::`vftable' ; call CCharString::CCharString() ; lea ecx,[esp+0Ch] ; push ecx ; mov ecx,edi ; call CCharString::operator= ; mov eax,[esp+0Ch] ; test eax,eax ; jne C ; xor ecx,ecx ; mov eax,offset "" ; jmp D ; C: mov ecx,[eax+4] ; mov eax,[eax] ; D: push ecx ; mov edx,eax ; xor ecx,ecx ; call Calc ; lea ecx,[esp+0Ch] ; mov [esi+0x70],eax ; call CCharString::~CCharString ; pop edi ; mov eax,esi ; pop esi ; ret 4
// Identity: Ego_r.pdb + FableWin.pdb ??0CModeUnderground@NCreatureMode@@QAE@AAVCThing@@@Z (both PDBs' type records: a user-declared public ctor taking CThing&); the vtable it stores
//   is RTTI .?AVCModeUnderground@NCreatureMode@@ (direct base CModeStandBase@0); its caller is NCreatureMode::CModeUnderground::Alloc.
// Respell (agent BEH round three, NAME_FIXES.tsv): was ??0CModeUnderground@@QAE@PAVCThing@@@Z on the stand-in base CBase_00861e00 with local CCharString / CAnimFilterOfGroup /
//   CCRC models; now the class in namespace NCreatureMode over the shared engine/CModeStandBase.h (??0CModeStandBase@@QAE@AAVCThing@@@Z 0x00861E00) and
//   engine/CAnimFilterOfGroup.h with its inline constructor (FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR: Group default-constructed 0x0099E4B0,
//   assigned 0x0099EFB0, GroupCRC = the source string's CRC through the inline CCharString::GetCRC, CCRC::Calc 0x004014A0).
// Members: Ego_r.pdb CAnimFilterOfGroup Filter +0x68 (struct_layouts_egor.tsv; members after it, which the ctor does not touch, are not modelled).
//   Virtuals declared as the landed sibling rows spell them: FrameUpdate 0x008D9410, GetAnimFilter 0x007407E0, GetType 0x007407D0, OnDeactivate 0x008D6710.
// Shape: the member initialiser's implicit const char* -> CCharString conversion (the temporary is re-addressed with lea).
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
namespace NCreatureMode {
class CModeUnderground : public CModeStandBase {
public:
    CModeUnderground(CThing& thing);
    virtual void FrameUpdate();                                          // 0x008D9410
    virtual const CAnimFilterBase& GetAnimFilter() const;                // 0x007407E0
    virtual unsigned long GetType() const;                               // 0x007407D0
    virtual void OnDeactivate();                                         // 0x008D6710
    virtual void OnActivate();                                           // slot 5, 0x008D66E0
private:
    CAnimFilterOfGroup Filter;                                           // +0x68
};
CModeUnderground::CModeUnderground(CThing& thing)
    : CModeStandBase(thing), Filter("UNDERGROUND")
{
}
}
