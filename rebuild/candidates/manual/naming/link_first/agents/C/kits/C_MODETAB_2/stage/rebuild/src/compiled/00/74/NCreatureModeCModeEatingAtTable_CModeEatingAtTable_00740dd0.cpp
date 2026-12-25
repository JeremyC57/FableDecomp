// NCreatureMode::CModeEatingAtTable::CModeEatingAtTable(CThing*) -- base CModeStandBase(thing), own vtable, CAnimFilterOfGroup member at +0x68 built from CCharString(EAT_AT_TABLE, -1): string assigned, CRC of the name stored
// Leaf: ??0CModeEatingAtTable@NCreatureMode@@QAE@AAVCThing@@@Z
// Naming (PLAN3 kit V01): NCreatureMode::CModeEatingAtTable(CThing&) (Ego_r.pdb / FableWin.pdb ??0CModeEatingAtTable@NCreatureMode@@QAE@AAVCThing@@@Z;
//   RTTI .?AVCModeEatingAtTable@NCreatureMode@@ at vtable 0x01268064, ??_7CModeEatingAtTable@NCreatureMode@@6B@); was the global-scope stand-in CModeEatingAtTable(CThing*).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00740DD0, oracle length 116 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax,[esp+4] ; push esi ; push edi ; push eax ; mov esi,ecx ; call CModeStandBase::CModeStandBase ; push -1 ; push offset "EAT_AT_TABLE" ; lea ecx,[esp+14h] ; mov dword ptr [esi],offset CModeEatingAtTable::`vftable' ; call CCharString::CCharString(const char*, long) ; lea edi,[esi+0x6c] ; mov ecx,edi ; mov dword ptr [esi+0x68],offset CAnimFilterOfGroup::`vftable' ; call CCharString::CCharString() ; lea ecx,[esp+0Ch] ; push ecx ; mov ecx,edi ; call CCharString::operator= ; mov eax,[esp+0Ch] ; test eax,eax ; jne C ; xor ecx,ecx ; mov eax,offset "" ; jmp D ; C: mov ecx,[eax+4] ; mov eax,[eax] ; D: push ecx ; mov edx,eax ; xor ecx,ecx ; call Calc ; lea ecx,[esp+0Ch] ; mov [esi+0x70],eax ; call CCharString::~CCharString ; pop edi ; mov eax,esi ; pop esi ; ret 4
// One-argument constructor of a CModeStandBase-derived class: the base constructor @ 0x00861E00
// runs with the owner, this class's vtable (0x01268064) is installed, then the CAnimFilterOfGroup member at
// +0x68 (vtable 0x01267568) is constructed from a CCharString temporary built from the
// literal: the member's own constructor is inlined -- default-construct its string
// (@ 0x0099E4B0), assign the name (@ 0x0099EFB0) and store the name's CRC
// (Calc @ 0x004014A0, `__fastcall(seed, data, length)`, run over the empty literal when the
// string has no data block). The temporary is destroyed (@ 0x0099EAE0) before returning
// `this`. Names come from rtti-vtables.tsv. One of 46 bodies of this shape.
// Class (account C, 2026-12-24): the shared engine/CModeStandBase.h and engine/CAnimFilterOfGroup.h in place of the local copies; the class table 0x01268064 has retail's 12 slots.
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
class CModeEatingAtTable : public CModeStandBase {
public:
    CModeEatingAtTable(CThing& thing);                                   // 0x00740DD0
    virtual unsigned long GetType() const;                               // slot 1, 0x00740E50
    virtual const CAnimFilterBase& GetAnimFilter() const;                // slot 4, 0x00740E60
private:
    CAnimFilterOfGroup Filter;                                           // +0x68
};
CModeEatingAtTable::CModeEatingAtTable(CThing& thing)
    : CModeStandBase(thing), Filter("EAT_AT_TABLE")
{
}
}
