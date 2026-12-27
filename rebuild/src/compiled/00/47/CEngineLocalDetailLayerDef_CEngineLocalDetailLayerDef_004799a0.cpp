// CEngineLocalDetailLayerDef::CEngineLocalDetailLayerDef() -- the def constructor: the out-of-line CParentDefClassBase() 0x00430370, the CEngineLocalDetailLayerDef vtable, then the two empty vectors
// Leaf: ??0CEngineLocalDetailLayerDef@@QAE@XZ
// Retail: Fable.exe @ 0x004799A0. Identity: the vtable it stores, 0x012362E4, is RTTI .?AVCEngineLocalDetailLayerDef@@ : CParentDefClassBase;
//   Ego_r.pdb / FableWin.pdb ??0CEngineLocalDetailLayerDef@@QAE@XZ; engine/CEngineLocalDetailLayerDef.h places the constructor here.
// Callees: CParentDefClassBase::CParentDefClassBase 0x00430370 (Ego_r.pdb / FableWin.pdb ??0CParentDefClassBase@@QAE@XZ).
// Model: the shared engine/CEngineLocalDetailLayerDef.h and engine/CParentDefClassBase.h (retail def chain).
// Shape: definition_manager.obj is compiled for size, which aligns a function to one byte (its section has alignment 1 in FableWin.pdb and Ego_r.pdb): the size setting stands behind the includes, as in the Alloc rows.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CEngineLocalDetailObjectDef.h"
#include "engine/CEngineLocalDetailLayerDef.h"
#pragma optimize("s", on)

CEngineLocalDetailLayerDef::CEngineLocalDetailLayerDef()
{
}
