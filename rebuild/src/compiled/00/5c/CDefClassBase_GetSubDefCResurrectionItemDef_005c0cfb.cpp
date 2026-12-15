// CDefClassBase::GetSubDef<CResurrectionItemDef>(CDefPointer<const CResurrectionItemDef>* out) const -- the def's CResurrectionItemDef sub-def: look the sub-def
// index up by class name, fetch the def from the definition manager into *out; false when the def has no such sub-def
// Leaf: ??$GetSubDef@VCResurrectionItemDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCResurrectionItemDef@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C0CFB, 162 bytes, thiscall `ret 4`, frame-pointer size TU.
// Identity (sweep3 GetSubDef family; was the address-named CDefClassBase::GetSubDef_005c0cfb): Ego_r.pdb / FableWin.pdb name set
//   `??$GetSubDef@VCResurrectionItemDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCResurrectionItemDef@@@@@Z`
//   and the class-name literal 'CResurrectionItemDef' the body builds for the lookup (one retail body per T: no ICF, so each
//   instantiation is its own address). Same template model as the landed 0x0065F604 GetSubDef<CEntitySoundDef>.
//   The manager call @ 0x009ADA10 is Ego_r `?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z`,
//   the protected non-const overload: PDefManager (+0x1C) is a plain CDefinitionManager*, and Ego_r / FableWin list
//   the public const overload (QBE, CDefPointer<const CDefClassBase>) first, 0x30 bytes before it, as retail 0x009AD9E0
//   (called by the const CDefinitionManager::GetDef<T>) precedes 0x009ADA10. The index lookup is the def's virtual
//   slot 14 (+0x38), the const GetPSubDefInfo.
// Retail bytes:  push ebp ; mov ebp,esp ; push ecx ; push esi ; push edi ; push -1 ; mov esi,ecx ; push offset 'CResurrectionItemDef' ; lea ecx,[name] ; call CCharString::CCharString ; mov eax,[esi] ; lea ecx,[name] ; push ecx ; mov ecx,esi ; call [eax+38h] ; lea ecx,[name] ; mov edi,eax ; call CCharString::~CCharString ; test edi,edi ; je F ; push dword ptr [edi] ; mov ecx,[esi+1Ch] ; lea eax,[temp] ; push eax ; call GetPDefFromGlobalIndex ; mov esi,[eax] ; test esi,esi ; je C ; inc dword ptr [esi+4] ; C: mov eax,[temp] ; test eax,eax ; je A ; mov ecx,eax ; add eax,4 ; dec dword ptr [eax] ; cmp dword ptr [eax],0 ; jne N ; mov eax,[ecx] ; call [eax+4] ; N: and dword ptr [temp],0 ; A: mov edi,[out] ; mov ecx,[edi] ; cmp ecx,esi ; je K ; test ecx,ecx ; je B ; dec dword ptr [ecx+4] ; jne Z ; mov eax,[ecx] ; call [eax+4] ; Z: and dword ptr [edi],0 ; B: test esi,esi ; mov [edi],esi ; je R ; inc dword ptr [esi+4] ; K: test esi,esi ; je R ; dec dword ptr [esi+4] ; jne R ; mov e?x,[esi] ; mov ecx,esi ; call [e?x+4] ; R: mov al,1 ; jmp X ; F: xor al,al ; X: pop edi ; pop esi ; leave ; ret 4
// Body/shape (wave 2 class-model migration, 2026-10-30): the shared retail models (FABLE_RETAIL_DEF_CLASS_BASE) and the
//   FableWin.pdb member set of the template: T::StatGetTypeName() (inline; the class-name literal) feeds the const slot-14
//   GetPSubDefInfo; the manager's CDefPointer<CDefClassBase> temporary converts (template ctor, addref) into a local
//   CDefPointer<const CDefClassBase> and is released (the `mov edi,[eax+4] ; dec edi` shape); SetDynamicCast<const
//   CDefClassBase> assigns it into *out (release old, store, addref); the local's destructor releases (`dec [esi+4] ; jne`).
// Selection fix (PLAN3 S2_FC3S, advisor ruling S2_SUBDEF-4): the explicit specialization is now `inline` with an address-taking scaffolding
//   helper (r16's form), so this object emits the COMDAT pick-any (selection 2) as every caller copy does; HEAD emitted it NODUPLICATES (an
//   out-of-line explicit specialization), which a link with any caller copy rejected (LNK2005). Bytes and relocations unchanged.
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
#pragma optimize("s", on)

#include "fable_string.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CSubDefClassBase.h"
#include "engine/CDefPointer.h"

class CResurrectionItemDef : public CSubDefClassBase {                    // RTTI .?AVCResurrectionItemDef@@ : CSubDefClassBase
public:
    static CCharString __fastcall StatGetTypeName() { return CCharString("CResurrectionItemDef", -1); }   // ?StatGetTypeName@CResurrectionItemDef@@SI?AVCCharString@@XZ (inline)
    virtual void Transfer(CPersistContext&);                      // ?Transfer@CResurrectionItemDef@@UAEXAAVCPersistContext@@@Z
    virtual void Copy(const CDefClassBase*);                      // ?Copy@CResurrectionItemDef@@UAEXPBVCDefClassBase@@@Z
    virtual unsigned long GetSizeofClass();                       // ?GetSizeofClass@CResurrectionItemDef@@UAEKXZ
};

class CDefinitionManager {
    friend class CDefClassBase;
protected:
    CDefPointer<CDefClassBase> GetPDefFromGlobalIndex(long index);   // 0x009ADA10 (protected non-const overload; hidden result pointer)
};

template <> inline
bool CDefClassBase::GetSubDef<CResurrectionItemDef>(CDefPointer<const CResurrectionItemDef>* out) const
{
    const CSubDefInfo* info = GetPSubDefInfo(CResurrectionItemDef::StatGetTypeName());
    if (info) {
        CDefPointer<const CDefClassBase> def = PDefManager->GetPDefFromGlobalIndex(info->DefIndex);
        out->SetDynamicCast(def);
        return true;
    }
    return false;
}
namespace {   // Fidelity: scaffolding, not retail (emits the inline specialization's pick-any COMDAT, as its callers' copies; never called; r16's form)
typedef bool (CDefClassBase::*GetSubDefCResurrectionItemDefPtr)(CDefPointer<const CResurrectionItemDef>*) const;
GetSubDefCResurrectionItemDefPtr AddressOfGetSubDefCResurrectionItemDef() { return &CDefClassBase::GetSubDef<CResurrectionItemDef>; }
}
