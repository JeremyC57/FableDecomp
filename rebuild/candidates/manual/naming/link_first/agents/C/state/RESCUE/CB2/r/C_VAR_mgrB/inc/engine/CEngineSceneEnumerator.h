// Complete class (bases, virtual functions in slot order, access and signatures from both PDBs; slot addresses from the retail table); off by default.
#ifdef FABLE_RETAIL_VT_CENGINESCENEENUMERATOR
#ifndef FABLE_ENGINE_CENGINESCENEENUMERATOR_H
#define FABLE_ENGINE_CENGINESCENEENUMERATOR_H
#include "rebuild_abi.h"
class CEngineInternalPrimitiveBase;
#include "engine/CBaseClassNonCopyable.h"
class CEngineSceneEnumerator : public CBaseClassNonCopyable {
public:
#ifdef FABLE_RETAIL_CENGINESCENEENUMERATOR_CTOR_DECL   // row 0x00B31D80 alone: the constructor is compiler-made in the PDBs
    CEngineSceneEnumerator();
#endif
    virtual void ProcessPrimitive(CEngineInternalPrimitiveBase&) = 0;                                                        // slot 1 (new)
    // the destructor is implicit (compiler-made in the PDBs)
};
#endif
#endif
