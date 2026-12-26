#ifndef FABLE_ENGINE_CPERSISTCONTEXT_TRANSFERABLESUBCOMPONENTGENERICTYPE_H
#define FABLE_ENGINE_CPERSISTCONTEXT_TRANSFERABLESUBCOMPONENTGENERICTYPE_H
// CPersistContext_TransferableSubComponentGenericType: the interface that CPersistContext::TransferSubComponentLoadText and TransferSubComponentSaveText
// take (Ego_r.pdb, FableWin.pdb and Ego_d.pdb name the class). Three pure virtuals in the order of the class table 0x012338FC of its one derived class in
// Fable.exe; the names are those of the overrides in Ego_r.pdb and FableWin.pdb (SetDefaulValsApplied without the t: the PDB spelling).
#include "rebuild_abi.h"
class CPersistContext;
class CPersistContext_TransferableSubComponentGenericType {
public:
    virtual void Transfer(CPersistContext&) = 0;
    virtual bool AreDefaultValsApplied() = 0;
    virtual void SetDefaulValsApplied(bool) = 0;
};
FABLE_STATIC_ASSERT(sizeof(CPersistContext_TransferableSubComponentGenericType) == 4);
#endif
