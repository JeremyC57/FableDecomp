// std::vector<CHeroSoulsWaveDef>::resize(size_type n) -- STLport: resize(n, CHeroSoulsWaveDef())
// Leaf: ?resize@?$vector@VCHeroSoulsWaveDef@@V?$allocator@VCHeroSoulsWaveDef@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00f28810, 61 bytes, thiscall, `ret 4`.
// Identity (probable): its only caller is the landed 0x00F28610 (Transfer of the "Waves" vector), which persists CHeroSoulsRoundDef::Waves; the default element it builds is a 0x38-byte def record (Ego_r.pdb CHeroSoulsWaveDef: CDefClassBase, NumWaveCreatures, vector<CHeroSoulsCreatureDef> Creatures) whose member vector sits at +0x2C (destroyed through 0x00F26F70).
// Callees: CHeroSoulsWaveDef::CHeroSoulsWaveDef() 0x00F28850, vector<CHeroSoulsWaveDef>::resize(size_type, const CHeroSoulsWaveDef&) 0x00F28870, vector<CHeroSoulsCreatureDef>::~vector 0x00F26F70,
//   CResource::~CResource 0x009FC550 (after the inline CDefPointeeBase vtable store 0x01230BA0).
// Shape (family L148): the temporary's implicit destructor is inline: the member vector's destructor out of line, the
//   dead derived vtable stores dropped, CDefPointeeBase's kept before the out-of-line CResource destructor.
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CHEROSOULSWAVEDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CHEROSOULSWAVEDEF_DEF_VIRTUALS
#include "engine/CHeroSoulsCreatureDef.h"
#include "engine/CHeroSoulsWaveDef.h"

template void std::vector<CHeroSoulsWaveDef>::resize(unsigned int);
