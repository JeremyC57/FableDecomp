#pragma optimize("s",on)
// NPlayerGui::CDrawCrime::CDrawCrime(CPlayerGui&, std::vector<CDrawBase*>&) -- forwards both references to CDrawBase, then this class's vtable
// Leaf: ??0CDrawCrime@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0064D319, 28 bytes; size-mode TU as before (the row's pragma is HEAD's).
// Retail bytes:  push esi ; push [esp+0Ch] ; mov esi,ecx ; push [esp+0Ch] ; call CDrawBase::CDrawBase ; mov dword ptr [esi],offset CDrawCrime::`vftable' ; mov eax,esi ; pop esi ; ret 8
// Names (P4A_VFT1, PLAN4 ruling R3): the constructor is ??0CDrawCrime@NPlayerGui@@... in Ego_r.pdb (0x00690b68) and FableWin.pdb
//   (0x020e3bbc) publics, and the table already binds that spelling here (witness 0x0043B570 CPlayerGui::CPlayerGui). The class scope is
//   NPlayerGui::CDrawCrime in both PDBs' type records (Ego_r / FableWin TPI unique name VCDrawCrime@NPlayerGui@@) and in retail RTTI
//   .?AVCDrawCrime@NPlayerGui@@ (vftable 0x0125A568), so the vftable is ??_7CDrawCrime@NPlayerGui@@6B@ (was ??_7CDrawCrime@@6B@).
// Vftable slots (rtti-vtables-full.tsv): slot 0 = 0x0064431B, this class's ?ClearPrimitivesIfNecessary@CDrawCrime@NPlayerGui@@UAEXXZ (Ego_r 0x006873c5,
//   FableWin 0x020e3cb4; the landed row 0064431B binds it); slot 1 = 0x00442760, CDrawBase::ClearPrimitives (engine/NPlayerGui_CDrawBase.h VSLOTS order).
// Base constructor: ??0CDrawBase@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z 0x0064CC65 (Ego_r / FableWin; table witness 0x0064E1BE).
// Was a local model (struct CDrawBase / CDrawCrime with a placeholder v00, CPlayerGui* / void* arguments) emitting ??0CDrawCrime@@QAE@PAVCPlayerGui@@PAX@Z.
// Row-local model of CDrawCrime: no engine header declares the class (NF533-1; engine/CPlayerGui.h forward-declares it only).
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#include "engine/NPlayerGui_CDrawBase.h"
namespace NPlayerGui {
class CDrawCrime : public CDrawBase {
public:
    CDrawCrime(CPlayerGui& playerGui, std::vector<CDrawBase*>& illustrators);
    virtual void ClearPrimitivesIfNecessary();   // slot 0, 0x0064431B
};
CDrawCrime::CDrawCrime(CPlayerGui& playerGui, std::vector<CDrawBase*>& illustrators)
    : CDrawBase(playerGui, illustrators)
{
}
}
