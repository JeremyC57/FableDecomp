// std::vector<CArenaWaveDef>::resize(size_type n) -- STLport: resize(n, CArenaWaveDef())
// Leaf: ?resize@?$vector@VCArenaWaveDef@@V?$allocator@VCArenaWaveDef@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00f280a0, 61 bytes, thiscall, `ret 4`.
// Identity (probable): its only caller is the landed 0x00F27EA0 (Transfer of the "Waves" vector), which persists CArenaRoundDef::Waves; the default element it builds is a 0x3c-byte def record (Ego_r.pdb CArenaWaveDef: CDefClassBase, NumWaveCreatures, vector<CArenaCreatureDef> Creatures) whose member vector sits at +0x2C (destroyed through 0x00F25CE0).
// Callees: CArenaWaveDef::CArenaWaveDef() 0x00F280E0, vector<CArenaWaveDef>::resize(size_type, const CArenaWaveDef&) 0x00F28100, vector<CArenaCreatureDef>::~vector 0x00F25CE0,
//   CResource::~CResource 0x009FC550 (after the inline CDefPointeeBase vtable store 0x01230BA0).
// Shape (family L148): the temporary's implicit destructor is inline: the member vector's destructor out of line, the
//   dead derived vtable stores dropped, CDefPointeeBase's kept before the out-of-line CResource destructor.
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CARENAWAVEDEF_IMPLICIT_DTOR
#include "engine/CArenaCreatureDef.h"
#include "engine/CArenaWaveDef.h"

template void std::vector<CArenaWaveDef>::resize(unsigned int);
