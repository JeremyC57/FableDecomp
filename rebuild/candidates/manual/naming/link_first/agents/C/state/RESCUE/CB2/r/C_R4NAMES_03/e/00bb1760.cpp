// public: virtual void * __thiscall CEngineSubPrimitiveGameMesh::`scalar deleting dtor'(unsigned int)
// Leaf: ??_GCEngineSubPrimitiveGameMesh@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BB1760.
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS
#include "engine/CEngineSubPrimitiveBase.h"
class CEngineSubPrimitiveGameMesh : public CEngineSubPrimitiveBase { public:
    CEngineSubPrimitiveGameMesh() : CEngineSubPrimitiveBase(0) { }
};
void* MakeOne_00bb1760() { return new CEngineSubPrimitiveGameMesh; }
