// CDefClassBase::GetSubDef<CCreatureDef>(CDefPointer<const CCreatureDef>* out) const -- the def's CCreatureDef sub-def: look the sub-def
// index up by class name, fetch the def from the definition manager into *out; false when the def has no such sub-def
// Leaf: ??$GetSubDef@VCCreatureDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCCreatureDef@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00485815, 162 bytes, thiscall `ret 4`, frame-pointer size TU.
// Identity (sweep3 GetSubDef family; was the address-named CDefClassBase::GetSubDef_00485815): Ego_r.pdb / FableWin.pdb name set
//   `??$GetSubDef@VCCreatureDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCCreatureDef@@@@@Z`
//   and the class-name literal 'CCreatureDef' the body builds for the lookup (one retail body per T: no ICF, so each
//   instantiation is its own address). Same template model as the landed 0x0065F604 GetSubDef<CEntitySoundDef>.
//   The manager call @ 0x009ADA10 is Ego_r `?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z`,
//   the protected non-const overload: PDefManager (+0x1C) is a plain CDefinitionManager*, and Ego_r / FableWin list
//   the public const overload (QBE, CDefPointer<const CDefClassBase>) first, 0x30 bytes before it, as retail 0x009AD9E0
//   (called by the const CDefinitionManager::GetDef<T>) precedes 0x009ADA10. The index lookup is the def's virtual
//   slot 14 (+0x38), the const GetPSubDefInfo.
// Retail bytes:  push ebp ; mov ebp,esp ; push ecx ; push esi ; push edi ; push -1 ; mov esi,ecx ; push offset 'CCreatureDef' ; lea ecx,[name] ; call CCharString::CCharString ; mov eax,[esi] ; lea ecx,[name] ; push ecx ; mov ecx,esi ; call [eax+38h] ; lea ecx,[name] ; mov edi,eax ; call CCharString::~CCharString ; test edi,edi ; je F ; push dword ptr [edi] ; mov ecx,[esi+1Ch] ; lea eax,[temp] ; push eax ; call GetPDefFromGlobalIndex ; mov esi,[eax] ; test esi,esi ; je C ; inc dword ptr [esi+4] ; C: mov eax,[temp] ; test eax,eax ; je A ; mov ecx,eax ; add eax,4 ; dec dword ptr [eax] ; cmp dword ptr [eax],0 ; jne N ; mov eax,[ecx] ; call [eax+4] ; N: and dword ptr [temp],0 ; A: mov edi,[out] ; mov ecx,[edi] ; cmp ecx,esi ; je K ; test ecx,ecx ; je B ; dec dword ptr [ecx+4] ; jne Z ; mov eax,[ecx] ; call [eax+4] ; Z: and dword ptr [edi],0 ; B: test esi,esi ; mov [edi],esi ; je R ; inc dword ptr [esi+4] ; K: test esi,esi ; je R ; dec dword ptr [esi+4] ; jne R ; mov e?x,[esi] ; mov ecx,esi ; call [e?x+4] ; R: mov al,1 ; jmp X ; F: xor al,al ; X: pop edi ; pop esi ; leave ; ret 4
// Body/shape (wave 2 class-model migration, 2026-10-30): the shared retail models (FABLE_RETAIL_DEF_CLASS_BASE) and the
//   FableWin.pdb member set of the template: T::StatGetTypeName() (inline; the class-name literal) feeds the const slot-14
//   GetPSubDefInfo; the manager's CDefPointer<CDefClassBase> temporary converts (template ctor, addref) into a local
//   CDefPointer<const CDefClassBase> and is released (the `mov edi,[eax+4] ; dec edi` shape); SetDynamicCast<const
//   CDefClassBase> assigns it into *out (release old, store, addref); the local's destructor releases (`dec [esi+4] ; jne`).
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): the explicit specialization this row defined strongly clashed (LNK2005)
//   with the pick-any COMDAT every includer of engine/CDefClassBase_GetSubDef.h emits for the same template instance (Codex pass 32
//   row 0x0072FB70). The row now instantiates that shared body and takes its address in an anonymous-namespace helper, so it emits the
//   one pick-any COMDAT too (GOTCHAS nf86 / nf88 / nf135; the form of 0x008C7A70). The size / frame-pointer body comes from the header's
//   FABLE_RETAIL_CDEFCLASSBASE_CREATURE_OWNER_SIZE_PASS26 specialization (its optimize("y", off) / ("s", on) block ends with
//   optimize("", on)); the row's own row-head size pragmas are dropped: the block sets them around the one body.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_RESPAWN_PASS24
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFCLASSBASE_CREATURE_OWNER_SIZE_PASS26
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CCreatureDef.h"
namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared GetSubDef<CCreatureDef> so this object emits it out of line as a
// pick-any COMDAT (retail 0x00485815 is that out-of-line copy). Internal to this TU; never called.
bool (CDefClassBase::* ReferenceGetSubDefCCreatureDef())(CDefPointer<const CCreatureDef>*) const
{
    return &CDefClassBase::GetSubDef<CCreatureDef>;
}
}
