// CEnginePrimitiveHandle::CEnginePrimitiveHandle() -- the inline default constructor: CBaseClass(), the class table, a null Data pointer
// Leaf: ??0CEnginePrimitiveHandle@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041BE50, 25 bytes, /O2 (16-aligned). FableWin.pdb has the name.
// Callee: CBaseClass::CBaseClass 0x0099A2D0; the class table is 0x0122F598.
// Unit: the inline functions of engine/CEnginePrimitiveHandle.h. One handle that is built and destroyed makes VC7.1 emit them all, each equal to its retail body:
//   this constructor, Clear 0x0041BE70, the destructor 0x0041C4A0 (a thin row of this unit) and the deleting destructor 0x0041C500.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "engine/CEnginePrimitiveHandle.h"

namespace {
// Fidelity: scaffolding, not retail. The use that emits the inline functions.
void UseHandle() { CEnginePrimitiveHandle handle; }
}
