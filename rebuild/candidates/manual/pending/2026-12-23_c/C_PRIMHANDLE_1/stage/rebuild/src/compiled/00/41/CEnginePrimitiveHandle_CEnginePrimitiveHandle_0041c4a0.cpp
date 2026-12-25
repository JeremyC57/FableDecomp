// CEnginePrimitiveHandle::~CEnginePrimitiveHandle() -- the inline destructor: Clear() (tell the primitive that its last handle goes, release it), then the Data member's own release and ~CBaseClass
// Leaf: ??1CEnginePrimitiveHandle@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041C4A0, 93 bytes, /O2 (16-aligned); stores the class table 0x0122F598 (RTTI .?AVCEnginePrimitiveHandle@@).
//   Its deleting destructor is slot 0 of that table, 0x0041C500. Ego_r.pdb has ??_GCEnginePrimitiveHandle@@UAEPAXI@Z and ?Clear@CEnginePrimitiveHandle@@QAEXXZ.
// Callee: CBaseClass::~CBaseClass 0x0099A2E0 (tail jump).
// Unit: the inline functions of the handle, emitted by the row of the constructor 0x0041BE50, included below with no code of its own (thin row).
#include "../src/compiled/00/41/CEnginePrimitiveHandle_CEnginePrimitiveHandle_0041be50.cpp"
