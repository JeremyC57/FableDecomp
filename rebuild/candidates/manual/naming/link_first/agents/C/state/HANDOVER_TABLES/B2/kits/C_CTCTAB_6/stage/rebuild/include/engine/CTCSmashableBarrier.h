#ifndef FABLE_ENGINE_CTCSMASHABLEBARRIER_H
#define FABLE_ENGINE_CTCSMASHABLEBARRIER_H
// CTCSmashableBarrier: base and virtual functions of FableWin.pdb's class record, members of Ego_r.pdb.
#include "rebuild_abi.h"
#ifndef FABLE_RETAIL_VT_CTCSMASHABLEBASE
#define FABLE_RETAIL_VT_CTCSMASHABLEBASE
#endif
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#include "engine/CTCSmashableBase.h"
class CCharString;
class CTCSmashableBarrier : public CTCSmashableBase {
// Every virtual function of the class, in the order of the FableWin.pdb class record.
public:
    virtual CCharString GetClassTypeName() const;
protected:
    virtual void Smash();
 public:
    CTCSmashableBarrier(CThing& argument);
};
#endif
