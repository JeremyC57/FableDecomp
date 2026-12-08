// NScript::CGlobal_ToggleTimeDisplayScript::CGlobal_ToggleTimeDisplayScript(CGameScriptInterfaceBase& game) -- CScriptBase(), Game = &game, then the script vtable 0x012F57A0
// Leaf: ??0CGlobal_ToggleTimeDisplayScript@NScript@@QAE@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EECEF0, 27 bytes, thiscall, `ret 4`; calls CScriptBase::CScriptBase 0x00CB8110.
// Identity: CScriptInfoManager::RegisterScripts 00cd52d0 stores Alloc 00eed060 at 00cda044 with name "Global_ToggleTimeDisplay"; Alloc news + stores script vtable 012f57a0; PDB ?Alloc@CGlobal_ToggleTimeDisplayScript@NScript@@SIPAVCScriptBase@@; out-of-line copy of the ctor the Alloc inlines: base CScriptBase ctor 0x00CB8110 on ecx, stores the script vtable, ret 4 = PDB arity; PDB ??0CGlobal_ToggleTimeDisplayScript@NScript@@QAE@AAVCGameScriptInterfaceBase@@@Z; was CVtable_012f57a0::CVtable_012f57a0 (wave3/labels_alloc.tsv); PDB ??0CGlobal_ToggleTimeDisplayScript@NScript@@QAE@AAVCGameScriptInterfaceBase@@@Z in FableWin.pdb.
// Naming wave 35: was landed as the stand-in `??0CVtable_012f57a0@@QAE@PAX@Z` (00/ee/CVtable012f57a0_CVtable012f57a0_00eecef0.cpp) on a CBase_00cb8110 base; same bytes.
// Model: engine/CScriptBase.h; a global script has no master data (PDB ctor takes only the interface): Game +0x40.
// Re-port (agent BEH68, run uCT; BEH67 DEBT, the uDC 0x00EE90F0 form): the strong out-of-line constructor on a CScriptBase-only model (no
//   CLevelScriptNoMasterBase base, a user-declared destructor neither PDB has) becomes the pick-any copy of the class's in-class constructor, the one
//   the Alloc 0x00EED060 inlines: the same row-local class (no engine header models it; HEADER_REQUESTS.tsv) on engine/CLevelScriptNoMasterBase.h
//   (CTOR_INLINE), emitted by a placement-new use under inline_depth(0) (`Fidelity: scaffolding`, as 0x00CDD2F0 / 0x00EE90F0). Retail kept the
//   unreferenced out-of-line copy (/OPT:NOREF COMDAT); the LNK2005 pairs with the Alloc's / ??_G's pick-any copies go.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE
#include "engine/CLevelScriptNoMasterBase.h"
class CScriptDataBase;
class CPersistContext;
namespace NScript {
class CGlobal_ToggleTimeDisplayScript : public CLevelScriptNoMasterBase {
public:
    CGlobal_ToggleTimeDisplayScript(CGameScriptInterfaceBase& game) : CLevelScriptNoMasterBase(game) {}
    virtual void RegisterMain();
    virtual void Main();
    virtual void Init();
    virtual void OnPersist(CPersistContext&);
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase*, CGameScriptInterfaceBase&);
    bool TimeDisplayActive;                                              // +0x44
};
}
#include <new>                                         // placement new (the scaffolding use below)

namespace {
// Fidelity: scaffolding, not retail (the NF535-1 / NF542 form, as 0x00CDD2F0 / 0x00EE90F0): this internal, never-called use makes VC7.1 emit the
//   class's inline constructor as a pick-any COMDAT, the copy retail kept at 0x00EECEF0.
#pragma inline_depth(0)
void EmitToggleTimeDisplayScriptConstructor(void* where, CGameScriptInterfaceBase& game)
{
    new (where) NScript::CGlobal_ToggleTimeDisplayScript(game);
}
#pragma inline_depth()
}
