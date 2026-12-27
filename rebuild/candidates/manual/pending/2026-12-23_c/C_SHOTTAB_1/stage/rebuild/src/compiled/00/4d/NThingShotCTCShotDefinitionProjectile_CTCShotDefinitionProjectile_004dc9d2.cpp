// NThingShot::CTCShotDefinitionProjectile::~CTCShotDefinitionProjectile() -- lets the primitive handle go (tells the primitive about its last handle, drops the
//   count), then the base's destructor
// Leaf: ??1CTCShotDefinitionProjectile@NThingShot@@UAE@XZ
// Retail: Fable.exe 0x004DC9D2, 104 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CBaseClass::~CBaseClass 0x0099A2E0, NThingShot::CTCShotDefinitionBase::~CTCShotDefinitionBase 0x007BF2B0.
// Both PDBs mark the destructor as written by the compiler, so the shared header leaves it undeclared; the compiler writes it with the class table in the
//   constructor's file.
#include "../src/compiled/00/4d/NThingShotCTCShotDefinitionProjectile_CTCShotDefinitionProjectile_004dc991.cpp"
