#ifndef FABLE_ENGINE_CAISTATEGROUP_JACKOFBLADESSTAGE3_H
#define FABLE_ENGINE_CAISTATEGROUP_JACKOFBLADESSTAGE3_H

#include "engine/CAIStateGroup_JackOfBladesBase.h"

// Original Ego_r and FableWin typed base and virtual declarations.
class CAIStateGroup_JackOfBladesStage3 : public CAIStateGroup_JackOfBladesBase {
public:
#ifdef FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESSTAGE3_ALLOC_DECLS
    // Opt-in (agent BEH60, 2026-12-07, row 0x009032BC Alloc): the static factory ?Alloc@CAIStateGroup_JackOfBladesStage3@@SIPAVCAIStateGroupBase@@XZ
    // (Ego_r.pdb + FableWin.pdb). Declaration only; no ctor is declared (R1: compiler-generated in Ego_r + FableWin; retail inlines it at 0x009032BC).
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                   // 0x009032BC
#endif
    virtual void OnActivate();
    virtual void Update();
protected:
    virtual bool IsRunnable();
};

FABLE_STATIC_ASSERT_AT(15, sizeof(CAIStateGroup_JackOfBladesStage3) == 0x4c);   // pinned at its old line (BEH55)
#endif
