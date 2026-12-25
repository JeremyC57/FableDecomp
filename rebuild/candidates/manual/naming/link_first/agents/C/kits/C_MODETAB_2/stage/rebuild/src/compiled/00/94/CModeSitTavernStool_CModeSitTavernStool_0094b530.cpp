// Leaf: ??0CModeSitTavernStool@NCreatureMode@@QAE@AAVCThing@@@Z
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x008D7CA0 ??0CModeSitBase@NCreatureMode@@QAE@AAVCThing@@@Z (was ??0CModeSitBase@@QAE@PAVCThing@@@Z); the model class is wrapped in namespace NCreatureMode (PDB scope) with a using-declaration
// CModeSitTavernStool::CModeSitTavernStool(CThing*) -- base CModeSitBase(thing), own vtable, CAnimFilterOfGroup member at +0x2c built from CCharString(SIT_TAVERN_STOOL, -1): string assigned, CRC of the name stored
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0094B530, oracle length 116 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax,[esp+4] ; push esi ; push edi ; push eax ; mov esi,ecx ; call CModeSitBase::CModeSitBase ; push -1 ; push offset "SIT_TAVERN_STOOL" ; lea ecx,[esp+14h] ; mov dword ptr [esi],offset CModeSitTavernStool::`vftable' ; call CCharString::CCharString(const char*, long) ; lea edi,[esi+0x30] ; mov ecx,edi ; mov dword ptr [esi+0x2c],offset CAnimFilterOfGroup::`vftable' ; call CCharString::CCharString() ; lea ecx,[esp+0Ch] ; push ecx ; mov ecx,edi ; call CCharString::operator= ; mov eax,[esp+0Ch] ; test eax,eax ; jne C ; xor ecx,ecx ; mov eax,offset "" ; jmp D ; C: mov ecx,[eax+4] ; mov eax,[eax] ; D: push ecx ; mov edx,eax ; xor ecx,ecx ; call Calc ; lea ecx,[esp+0Ch] ; mov [esi+0x34],eax ; call CCharString::~CCharString ; pop edi ; mov eax,esi ; pop esi ; ret 4
// One-argument constructor of a CModeSitBase-derived class: the base constructor @ 0x008D7CA0
// runs with the owner, this class's vtable (0x01292FF8) is installed, then the CAnimFilterOfGroup member at
// +0x2c (vtable 0x01267568) is constructed from a CCharString temporary built from the
// literal: the member's own constructor is inlined -- default-construct its string
// (@ 0x0099E4B0), assign the name (@ 0x0099EFB0) and store the name's CRC
// (Calc @ 0x004014A0, `__fastcall(seed, data, length)`, run over the empty literal when the
// string has no data block). The temporary is destroyed (@ 0x0099EAE0) before returning
// `this`. Names come from rtti-vtables.tsv. One of 46 bodies of this shape.
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeSitFloor.h and engine/CAnimFilterOfGroup.h in place of the local copies; the class table 0x01292ff8 has retail's 12 slots.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_NCREATUREMODE_CMODESITBASE_FRAMEUPDATE
#define FABLE_RETAIL_NCREATUREMODE_CMODESITBASE_ANIMUPDATE
#define FABLE_RETAIL_NCREATUREMODE_CMODESITBASE_ONACTIVATE
#define FABLE_RETAIL_NCREATUREMODE_CMODESITTAVERNSTOOL
#define FABLE_RETAIL_NCREATUREMODE_CMODESITTAVERNSTOOL_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/NCreatureMode_CModeSitFloor.h"
namespace NCreatureMode {
CModeSitTavernStool::CModeSitTavernStool(CThing& thing)
    : CModeSitBase(thing), Filter("SIT_TAVERN_STOOL")
{
}
}
