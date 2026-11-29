#ifndef FABLE_ENGINE_NPLAYERGUI_CDRAWSTATUPDATES_H
#define FABLE_ENGINE_NPLAYERGUI_CDRAWSTATUPDATES_H
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWSTATUPDATES
// NPlayerGui::CDrawStatUpdates (new, HP17, RHP16-2): RTTI .?AVCDrawStatUpdates@NPlayerGui@@ (vftable 0x0125A5F4: slot 0 the override
// 0x00644393, slot 1 the base ClearPrimitives 0x00442760). Members in Ego_r.pdb order and types (struct_layouts_egor.tsv; Ego_r's own
// offsets are 4 higher, its CDrawBase handle vector being 16 bytes) on the retail-sized engine/NPlayerGui_CDrawBase.h (0x28), so the
// retail offsets follow by construction. Pinned to retail code:
//   LastRenownChange   +0x28  ctor 0x0064E0A1 `mov [esi+28h],eax`; CPlayerGui::AddRenownChange 0x00437920 stores it through
//                             PDrawStatUpdates (+0x1A8)
//   LastMoralityChange +0x2C  ctor `mov [esi+2Ch],eax`; CPlayerGui::AddMoralityChange 0x00437930 `mov eax,[ecx+1A8h] ;
//                             mov [eax+2Ch],ecx`
//   Initialised        +0x30  ctor `mov byte ptr [esi+30h],al`
//   PreviousStats      +0x34  ctor `lea ecx,[esi+34h]`, three zeroed words, then vector<long>::resize(6) 0x004433F0
// sizeof 0x40. Name sets: Ego_r.pdb / FableWin.pdb ??0CDrawStatUpdates@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@..@std@@@Z,
// ?ClearPrimitivesIfNecessary@CDrawStatUpdates@NPlayerGui@@UAEXXZ, ?Update@CDrawStatUpdates@NPlayerGui@@QAEXXZ,
// ?Draw@CDrawStatUpdates@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z; FableWin.pdb (inline in retail) SetAsInitialised(bool),
// SetRenownChange(long), SetMoralityChange(long), GetRenownChange() const, GetMoralityChange() const. No destructor is declared:
// retail's ~CDrawStatUpdates 0x00441B90 is the implicit one (a user-declared one would store the vftable).
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/NPlayerGui_CDrawBase.h"
class CEnginePrimitivePrepareInfo;
namespace NPlayerGui {
class CDrawStatUpdates : public CDrawBase {
public:
    CDrawStatUpdates(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators);   // 0x0064E0A1
    virtual void ClearPrimitivesIfNecessary();                               // 0x00644393 (slot 0)
    void Update();                                                           // 0x0064A060
    void Draw(const CEnginePrimitivePrepareInfo& info);                      // 0x00644334
    void SetAsInitialised(bool initialised) { Initialised = initialised; }
    void SetRenownChange(long change) { LastRenownChange = change; }
    void SetMoralityChange(long change) { LastMoralityChange = change; }
    long GetRenownChange() const { return LastRenownChange; }
    long GetMoralityChange() const { return LastMoralityChange; }
protected:
    long LastRenownChange;                                                   // +0x28
    long LastMoralityChange;                                                 // +0x2c
    bool Initialised;                                                        // +0x30
    std::vector<long> PreviousStats;                                         // +0x34 (STLport, 12 bytes)
};
}
FABLE_STATIC_ASSERT(sizeof(NPlayerGui::CDrawStatUpdates) == 0x40);
#endif
#endif
