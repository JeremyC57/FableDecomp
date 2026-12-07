#ifndef FABLE_ENGINE_CAISTATEGROUP_SCRIPTINGBASE_H
#define FABLE_ENGINE_CAISTATEGROUP_SCRIPTINGBASE_H
#include "engine/CAIStateGroupBase.h"
#ifndef FABLE_RETAIL_CAISTATEGROUP_SCRIPTINGBASE_UNIT
template<class TBase>class CAIStateGroup_ScriptingBase:public TBase {protected:void Fired();long NextFrameFireable;};
#else
// Retail opt-in (agent BEH63, the PerformAction unit; add-only, no layout change): the template's protected members as the PDBs spell them for
// CAIStateGroup_ScriptingBase<CAIStateGroupBase> (retail vftable 0x0128B044, RTTI .?AV?$CAIStateGroup_ScriptingBase@VCAIStateGroupBase@@@@):
//   ctor     ??0?$CAIStateGroup_ScriptingBase@VCAIStateGroupBase@@@@IAE@XZ (one PDB), retail 0x008FE95B (base ctor, NextFrameFireable = 0, vptr);
//   Fired    ?Fired@?$CAIStateGroup_ScriptingBase@VCAIStateGroupBase@@@@IAEXXZ (Ego_r + FableWin), retail 0x009350C0 (landed);
//   CanFire  ?CanFire@?$CAIStateGroup_ScriptingBase@VCAIStateGroupBase@@@@IAE_NXZ (Ego_r + FableWin), retail 0x00935160 (non-virtual:
//            CAIStateGroup_PerformAction::IsRunnable 0x009352B0 tail-jumps to it);
//   NextFrameFireable +0x14 (Ego_r layout). The destructor stays implicit: retail's ??_G 0x008FEA25 calls ~CAIStateGroupBase 0x008FD288 directly.
template<class TBase>class CAIStateGroup_ScriptingBase:public TBase {
protected:
    CAIStateGroup_ScriptingBase();
    void Fired();
    bool CanFire();
    long NextFrameFireable;
};
#endif
#endif
