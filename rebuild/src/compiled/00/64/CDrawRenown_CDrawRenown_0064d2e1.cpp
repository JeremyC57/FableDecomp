#pragma optimize("s",on)
// NPlayerGui::CDrawRenown::CDrawRenown(CPlayerGui&, std::vector<CDrawBase*>&) -- forwards both references to CDrawBase, then this class's vtable
// Leaf: ??0CDrawRenown@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0064D2E1, 28 bytes; size-mode TU as before (the row's pragma is HEAD's).
// Retail bytes:  push esi ; push [esp+0Ch] ; mov esi,ecx ; push [esp+0Ch] ; call CDrawBase::CDrawBase ; mov dword ptr [esi],offset CDrawRenown::`vftable' ; mov eax,esi ; pop esi ; ret 8
// Names (P4A_VFT1, PLAN4 ruling R3): the constructor is ??0CDrawRenown@NPlayerGui@@... in Ego_r.pdb (0x00690b30) and FableWin.pdb
//   (0x020e2e2b) publics, and the table already binds that spelling here (witness 0x0043B570 CPlayerGui::CPlayerGui). The class scope is
//   NPlayerGui::CDrawRenown in both PDBs' type records (Ego_r / FableWin TPI unique name VCDrawRenown@NPlayerGui@@) and in retail RTTI
//   .?AVCDrawRenown@NPlayerGui@@ (vftable 0x0125A550), so the vftable is ??_7CDrawRenown@NPlayerGui@@6B@ (was ??_7CDrawRenown@@6B@).
// Vftable slots (rtti-vtables-full.tsv): slot 0 = 0x0064427C, this class's ?ClearPrimitivesIfNecessary@CDrawRenown@NPlayerGui@@UAEXXZ (Ego_r 0x00687234,
//   FableWin 0x020e3029; unlanded; the slot name is the PDB spelling, vtgate2's PDB-name path); slot 1 = 0x00442760, CDrawBase::ClearPrimitives (engine/NPlayerGui_CDrawBase.h VSLOTS order).
// Base constructor: ??0CDrawBase@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z 0x0064CC65 (Ego_r / FableWin; table witness 0x0064E1BE).
// Was a local model (struct CDrawBase / CDrawRenown with a placeholder v00, CPlayerGui* / void* arguments) emitting ??0CDrawRenown@@QAE@PAVCPlayerGui@@PAX@Z.
// Row-local model of CDrawRenown: no engine header declares the class (NF533-1; engine/CPlayerGui.h forward-declares it only).
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#include "engine/NPlayerGui_CDrawBase.h"
namespace NPlayerGui {
class CDrawRenown : public CDrawBase {
public:
    CDrawRenown(CPlayerGui& playerGui, std::vector<CDrawBase*>& illustrators);
    virtual void ClearPrimitivesIfNecessary();   // slot 0, 0x0064427C
};
CDrawRenown::CDrawRenown(CPlayerGui& playerGui, std::vector<CDrawBase*>& illustrators)
    : CDrawBase(playerGui, illustrators)
{
}
}
