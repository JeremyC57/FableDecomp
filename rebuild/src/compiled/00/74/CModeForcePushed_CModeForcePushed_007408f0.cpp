// NCreatureMode::CModeForcePushed::CModeForcePushed(CThing& thing) -- the CTCCreatureModeManager::CModeBase base constructor with the owner, this mode's vtable, then the CAnimFilterOfGroup
//   member Filter (+0x1c) built from "FORCE_PUSHED" through an implicit CCharString temporary (string assigned, CRC of the source string stored)
// Leaf: ??0CModeForcePushed@NCreatureMode@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007408F0, 116 bytes, thiscall, `ret 4`.
// Retail bytes:  mov eax,[esp+4] ; push esi ; push edi ; push eax ; mov esi,ecx ; call CModeBase::CModeBase ; push -1 ; push offset "FORCE_PUSHED" ; lea ecx,[esp+14h] ; mov dword ptr [esi],offset CModeForcePushed::`vftable' ; call CCharString::CCharString(const char*, long) ; lea edi,[esi+0x20] ; mov ecx,edi ; mov dword ptr [esi+0x1c],offset CAnimFilterOfGroup::`vftable' ; call CCharString::CCharString() ; lea ecx,[esp+0Ch] ; push ecx ; mov ecx,edi ; call CCharString::operator= ; mov eax,[esp+0Ch] ; test eax,eax ; jne C ; xor ecx,ecx ; mov eax,offset "" ; jmp D ; C: mov ecx,[eax+4] ; mov eax,[eax] ; D: push ecx ; mov edx,eax ; xor ecx,ecx ; call Calc ; lea ecx,[esp+0Ch] ; mov [esi+0x24],eax ; call CCharString::~CCharString ; pop edi ; mov eax,esi ; pop esi ; ret 4
// Identity: Ego_r.pdb + FableWin.pdb ??0CModeForcePushed@NCreatureMode@@QAE@AAVCThing@@@Z (both PDBs' type records: a user-declared public ctor taking CThing&); the vtable it stores
//   is RTTI .?AVCModeForcePushed@NCreatureMode@@ (direct base CTCCreatureModeManager::CModeBase@0); its caller is NCreatureMode::CModeForcePushed::Alloc.
// Respell (agent BEH round three, NAME_FIXES.tsv): was ??0CModeForcePushed@@QAE@PAVCThing@@@Z on the stand-in base CModeBase with local CCharString / CAnimFilterOfGroup /
//   CCRC models; now the class in namespace NCreatureMode over the shared engine/CTCCreatureModeManager.h (FABLE_RETAIL_CMODEBASE_CTOR) (??0CModeBase@CTCCreatureModeManager@@QAE@AAVCThing@@@Z 0x0073EAC0) and
//   engine/CAnimFilterOfGroup.h with its inline constructor (FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR: Group default-constructed 0x0099E4B0,
//   assigned 0x0099EFB0, GroupCRC = the source string's CRC through the inline CCharString::GetCRC, CCRC::Calc 0x004014A0).
// Members: Ego_r.pdb CAnimFilterOfGroup Filter +0x1c (struct_layouts_egor.tsv; members after it, which the ctor does not touch, are not modelled).
//   Virtuals declared as the landed sibling rows spell them: GetAnimFilter 0x00740980, GetType 0x00740970.
// Shape: the member initialiser's implicit const char* -> CCharString conversion (the temporary is re-addressed with lea).
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
namespace NCreatureMode {
class CModeForcePushed : public CTCCreatureModeManager::CModeBase {
public:
    CModeForcePushed(CThing& thing);
    virtual const CAnimFilterBase& GetAnimFilter() const;                // 0x00740980
    virtual unsigned long GetType() const;                               // 0x00740970
    virtual void AnimUpdate(CAnimateThing& animation);                   // slot 2, 0x008D6E80
private:
    CAnimFilterOfGroup Filter;                                           // +0x1c
};
CModeForcePushed::CModeForcePushed(CThing& thing)
    : CTCCreatureModeManager::CModeBase(thing), Filter("FORCE_PUSHED")
{
}
}
