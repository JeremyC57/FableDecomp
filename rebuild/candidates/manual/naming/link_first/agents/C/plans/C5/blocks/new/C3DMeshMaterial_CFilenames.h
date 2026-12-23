// Complete class (bases, virtual functions in slot order, access and signatures from both PDBs; slot addresses from the retail table); off by default.
#ifdef FABLE_RETAIL_VT_C3DMESHMATERIAL_CFILENAMES
#ifndef FABLE_ENGINE_C3DMESHMATERIAL_CFILENAMES_H
#define FABLE_ENGINE_C3DMESHMATERIAL_CFILENAMES_H
#include "rebuild_abi.h"
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#endif
#include "engine/CIVCountedPointeeBase.h"
class C3DMeshMaterial { public:
class CFilenames : public CIVCountedPointeeBase {
    // the destructor is implicit (compiler-made in the PDBs)
public:   // members: size only
    unsigned char _body[0x20];
}; };
#endif
#endif
