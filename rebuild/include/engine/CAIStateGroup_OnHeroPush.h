#ifndef FABLE_ENGINE_CAISTATEGROUP_ONHEROPUSH_H
#define FABLE_ENGINE_CAISTATEGROUP_ONHEROPUSH_H
// CAIStateGroup_OnHeroPush (chunk Q9, row 0x0092B900 Update; new header): the AI state group that turns a pushed creature along
// the push and plays its pushed animation. Layout: Ego_r.pdb CAIStateGroup_OnHeroPush (struct_layouts_egor.tsv, 32 bytes):
// PushDir +0x14 after the 0x14-byte CAIStateGroupBase; retail matches (0x0092B942 `lea esi,[edi+14h]`). Only the row's method is
// declared (Ego_r.pdb ?Update@CAIStateGroup_OnHeroPush@@UAEXXZ, virtual).
#include "rebuild_abi.h"
#include "engine/C3DVector.h"
#include "engine/CAIStateGroupBase.h"
#ifdef FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
class CCharString; class CAIStateGroupBase;
#endif
class CAIStateGroup_OnHeroPush : public CAIStateGroupBase {
#ifdef FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
public: static CCharString FABLE_FASTCALL GetName(); static CAIStateGroupBase* FABLE_FASTCALL Alloc(); private:
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUP_ONHEROPUSH_ISRUNNABLE
// Opt-in (agent BEH7, 2026-12-06, row 0x00901E05 Alloc): the slot-11 override of retail vftable 0x0128AF6C, the landed row 0x0092B800
// (Ego_r.pdb + FableWin.pdb ?IsRunnable@CAIStateGroup_OnHeroPush@@UAE_NXZ, public virtual). Declaration only; no layout or vfptr change.
public:
    virtual bool IsRunnable();                                           // slot 11 0x0092B800
#endif
public:
    virtual void Update();                                               // 0x0092B900
private:
    C3DVector PushDir;                                                   // +0x14
};
FABLE_STATIC_ASSERT_AT(16, sizeof(CAIStateGroup_OnHeroPush) == 0x20);
#endif
