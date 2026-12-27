// std::vector<CArenaRoundDef>::resize(size_type n) -- STLport: resize(n, CArenaRoundDef())
// Leaf: ?resize@?$vector@VCArenaRoundDef@@V?$allocator@VCArenaRoundDef@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00f34bf0, 61 bytes, thiscall, `ret 4`.
// Identity (probable): its only caller is the landed 0x00F349F0 (TransferVectorOfSubComponents<CArenaRoundDef>), which persists a vector<CArenaRoundDef>; the default element it builds is a 0x38-byte def record (Ego_r.pdb CArenaRoundDef: CDefClassBase, NumWaves, vector<CArenaWaveDef> Waves) whose member vector sits at +0x2C (destroyed through 0x00F25B70).
// Callees: CArenaRoundDef::CArenaRoundDef() 0x00F34C30, vector<CArenaRoundDef>::resize(size_type, const CArenaRoundDef&) 0x00F34C50, vector<CArenaWaveDef>::~vector 0x00F25B70,
//   CResource::~CResource 0x009FC550 (after the inline CDefPointeeBase vtable store 0x01230BA0).
// Shape (family L148): the temporary's implicit destructor is inline: the member vector's destructor out of line, the
//   dead derived vtable stores dropped, CDefPointeeBase's kept before the out-of-line CResource destructor.
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CARENAROUNDDEF_IMPLICIT_DTOR
#include "engine/CArenaWaveDef.h"
#include "engine/CArenaRoundDef.h"

template void std::vector<CArenaRoundDef>::resize(unsigned int);
