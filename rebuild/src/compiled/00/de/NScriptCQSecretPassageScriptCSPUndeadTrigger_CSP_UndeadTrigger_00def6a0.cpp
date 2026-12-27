// NScript::CQ_SecretPassageScript::CSP_UndeadTrigger::CSP_UndeadTrigger(CQ_SecretPassageScript& parent, CScriptDataBase* data, const CScriptThing& me) -- script-module object constructor: context from the owner, a copied CScriptThing, the owner, three cleared words, a default CScriptThing, then the argument
// Leaf: ??0CSP_UndeadTrigger@CQ_SecretPassageScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Grade: RELOCATION_MATCH (retry 10, RTM 3077) -- the three zero words at +0x1c modelled as a 12-byte STLport vector (start, finish, alloc-proxy end with its own constructor): `mov ecx,edi` (the +0x28 CScriptThing's this) schedules between the second and third zero store as in retail
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DEF6A0, length 91 bytes (+5 int3 padding).
// Retail bytes:  push ebx ; push esi ; push edi ; mov edi,[esp+10h] ; mov eax,[edi+40h] ; mov esi,ecx ; mov [esi+4],eax ;
//                mov eax,[esp+18h] ; push eax ; lea ecx,[esi+8] ; mov dword ptr [esi],012C3224h ; call CScriptThing(const&) ;
//                mov [esi+14h],edi ; mov dword ptr [esi],012DDF3Ch ; xor ebx,ebx ; lea edi,[esi+28h] ; mov [esi+1Ch],ebx ;
//                mov [esi+20h],ebx ; mov ecx,edi ; mov [esi+24h],ebx ; call CBaseClass::CBaseClass ; mov ecx,[esp+14h] ;
//                mov dword ptr [edi],01238C8Ch ; mov [edi+4],ebx ; mov [edi+8],ebx ; pop edi ; mov [esi+18h],ecx ;
//                mov eax,esi ; pop esi ; pop ebx ; ret 0Ch
// Manifest label "CRenderManagerCore::CRenderManagerCore" is propagated and wrong: the vtables are those of the script
// module (no RTTI: 0x012DDF3C derived, 0x012C3224 its base, the same base as the landed script factories such as
// 0x00D62360) and 0x01238C8C is CScriptThing (rtti-vtables.tsv). Callees: CScriptThing copy constructor @ 0x004ABE90,
// CBaseClass::CBaseClass @ 0x0099A2D0 (the root of the default-constructed CScriptThing at +0x28).
// Shape: the context word precedes the base vtable store (root class, its own vtable store dead); the owner store
// precedes the derived vtable (plain initialiser of the derived class); the three zero words follow it; the
// default CScriptThing at +0x28 is an inline constructor over the out-of-line CBase; the argument is stored last
// (a body assignment after the member constructors).
// Naming wave 35: identity reg 00deccb0 "SP_UndeadTrigger" in 00decad0; Alloc 00def620; vtable 012ddf3c; called by the Alloc after operator new; PDB ??0CSP_UndeadTrigger@CQ_SecretPassageScript@NScript@@; refs(call)=Alloc; Anniversary RTTI agrees (high); was CVtable_012ddf3c::CVtable_012ddf3c (wave3/labels_alloc.tsv); PDB ??0CSP_UndeadTrigger@CQ_SecretPassageScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z in FableWin.pdb.
//   Was `??0CVtable_012ddf3c@@QAE@PAUCScript@@PAXABVCScriptThing@@@Z`: the parent stand-in CScript is the PDB outer NScript::CQ_SecretPassageScript and the class is nested in it with the PDB
//   parameter types (the parent by reference, as the PDB spells it; same pointer ABI); same bytes.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_CQ_SECRETPASSAGESCRIPT_UNDEADTRIGGER
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/NScript_CQ_SecretPassageScript.h"
inline CScriptThing::CScriptThing() { }

NScript::CQ_SecretPassageScript::CSP_UndeadTrigger::CSP_UndeadTrigger(CQ_SecretPassageScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(&parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}
