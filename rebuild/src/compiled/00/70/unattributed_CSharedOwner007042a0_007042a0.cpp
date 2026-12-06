// CThingObject::~CThingObject() (compiler-generated) -- releases PDef (the CDefPointer<const CThingObjectDef> at +0xD0: in-place count drop,
//   the pointee's slot-1 Delete at zero, the word cleared), then ~CThingGameObject 0x00838A00 as a tail jump
// Leaf: ??1CThingObject@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007042A0, 41 bytes, ending `jmp 0x00838A00`. Called by ??_GCThingObject 0x00704280.
// Port (agent BEH27, 2026-12-06, the 0x007031C0 unit): was an unattributed local model ??1CSharedOwner_007042a0@@QAE@XZ (/Oa) binding 0x00838A00 as
//   ??1CThingGameObject@@QAE@XZ; now a thin row of the ctor row 0x007031C0, whose TU emits the implicit ~CThingObject as a COMDAT (Ego_r +
//   FableWin type records: public virtual compiler-generated). ??1CThingObject@@UAE@XZ: FableWin.pdb, one PDB set (NAME_FIXES, landing beh26).
#include "../src/compiled/00/70/CThingObject_CThingObject_007031c0.cpp"
