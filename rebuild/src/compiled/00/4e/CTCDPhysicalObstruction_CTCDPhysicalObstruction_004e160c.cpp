// CTCDPhysicalObstruction::~CTCDPhysicalObstruction() -- physical-obstruction thing component teardown: clear the three primitive handles (each tells its primitive when it held the last reference), destroy the obstruction-thing vector, then the CTCBase base
// Leaf: ??1CTCDPhysicalObstruction@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E160C, 278 bytes (ends in a `jmp` to the base destructor); called only by
//   its scalar deleting destructor 0x004E15F0 (manifest label "CLandscapeBackgroundPatch::vector_deleting_destructor"
//   is propagated).
// Callees: the primitive's virtual slots 3 (+0xc, OnLastHandleReleased(handle)) and 1 (+4, destroy at the last
//   reference), ~CBaseClass 0x0099A2E0 (each handle's base), vector<CIntelligentPointer<CThing> >::~vector 0x004406D0
//   (out of line), CTCBase::~CTCBase 0x00686830 (tail jump; manifest "~CChunkedFileChunk" is propagated).
// Layout = Ego_r.pdb CTCDPhysicalObstruction (as the landed ctor 0x004DF14B, RTTI vtable 0x01241C0C): CTCDriverBase
//   (CTCBase) +0x00..+0x0b, StartPos/EndPos +0x0c/+0x18, LifeTimer +0x24, Radius +0x28, ThingsToIgnoreObstruction
//   (vector<CIntelligentPointer<CThing> >, 12 bytes in retail STLport) +0x2c, line1/line2/line3 (CEnginePrimitiveHandle,
//   vtable 0x0122F598 + counted Data pointer) +0x38/+0x40/+0x48 (PDB +0x3c.., 4 high for the 16-byte PDB vector).
//   The handle model is the landed size-TU CTCStockItem::~CTCStockItem 0x004DE44D one. CTCDriverBase declares no
//   destructor, so the tail jump goes to ~CTCBase.
// Shape: no store of this class's table: the class declares no destructor and VC7.1 drops the store in a destructor of its own making. The members die in
//   reverse order, each handle's inline destructor clears it.
// TU: the file of the constructor 0x004DF14B stores the class table, and with it the compiler writes the deleting destructor and this implicit destructor; that file is
//   included with no code of its own.
#include "../src/compiled/00/4d/CTCDPhysicalObstruction_CTCDPhysicalObstruction_004df14b.cpp"
