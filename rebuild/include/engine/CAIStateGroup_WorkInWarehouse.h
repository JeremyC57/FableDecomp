#ifndef FABLE_ENGINE_CAISTATEGROUP_WORKINWAREHOUSE_H
#define FABLE_ENGINE_CAISTATEGROUP_WORKINWAREHOUSE_H
#include "engine/CAIStateGroup_MoveGoodsBase.h"
#include "engine/CVillageTaskCarryCrate.h"

// Ego_r RTTI and layout identify the MoveGoods base and PTask at +0x1c.
// Ego_r and FableWin PDBs agree on the public virtuals and private MoveCrates.
class CAIStateGroup_WorkInWarehouse : public CAIStateGroup_MoveGoodsBase {
public:
    virtual bool InitCreaturePosition();
    virtual void Cleanup();
    virtual bool IsRunnable();
    virtual void Update();
private:
    bool MoveCrates();
    CIntelligentPointer<CVillageTaskCarryCrate> PTask;
public:
    static void CheckRetailLayout() {
        FABLE_STATIC_ASSERT(offsetof(CAIStateGroup_WorkInWarehouse, PTask) == 0x1c);
    }
#ifdef FABLE_RETAIL_CAISTATEGROUP_WORKINWAREHOUSE_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x009024AE CAIStateGroup_WorkInWarehouse::Alloc, which tail-jumps to it): the out-of-line default
    // constructor 0x008FFD3A ??0CAIStateGroup_WorkInWarehouse@@QAE@XZ (Ego_r.pdb + FableWin.pdb; public) and the static factory
    // ?Alloc@CAIStateGroup_WorkInWarehouse@@SIPAVCAIStateGroupBase@@XZ (Ego_r.pdb + FableWin.pdb). Declarations only, no layout change.
public:
#ifndef FABLE_RETAIL_CAISTATEGROUP_WORKINWAREHOUSE_IMPLICIT_CTOR   // opt-in (account C, 2026-12-26; row 0x008FFD3A), rule R1: both PDBs mark this constructor compiler-generated and the class has an Alloc factory; the macro drops the declaration
    CAIStateGroup_WorkInWarehouse();                                      // 0x008FFD3A
#endif
    static class CAIStateGroupBase* FABLE_FASTCALL Alloc();
#endif
};
FABLE_STATIC_ASSERT_AT(22, sizeof(CAIStateGroup_WorkInWarehouse) == 0x24);
#endif
