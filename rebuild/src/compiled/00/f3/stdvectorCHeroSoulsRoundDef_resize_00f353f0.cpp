// std::vector<CHeroSoulsRoundDef>::resize(size_type n) -- STLport: resize(n, CHeroSoulsRoundDef())
// Leaf: ?resize@?$vector@VCHeroSoulsRoundDef@@V?$allocator@VCHeroSoulsRoundDef@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00f353f0, 61 bytes, thiscall, `ret 4`.
// Identity (probable): its only caller is the landed 0x00F351F0 (TransferVectorOfSubComponents<CHeroSoulsRoundDef>), which persists a vector<CHeroSoulsRoundDef>; the default element it builds is a 0x38-byte def record (Ego_r.pdb CHeroSoulsRoundDef: CDefClassBase, NumWaves, vector<CHeroSoulsWaveDef> Waves) whose member vector sits at +0x2C (destroyed through 0x00F26E20).
// Callees: CHeroSoulsRoundDef::CHeroSoulsRoundDef() 0x00F35430, vector<CHeroSoulsRoundDef>::resize(size_type, const CHeroSoulsRoundDef&) 0x00F35450, vector<CHeroSoulsWaveDef>::~vector 0x00F26E20,
//   CResource::~CResource 0x009FC550 (after the inline CDefPointeeBase vtable store 0x01230BA0).
// Shape (family L148): the temporary's implicit destructor is inline: the member vector's destructor out of line, the
//   dead derived vtable stores dropped, CDefPointeeBase's kept before the out-of-line CResource destructor.
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CHEROSOULSROUNDDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CHEROSOULSWAVEDEF_DEF_VIRTUALS
#include "engine/CHeroSoulsWaveDef.h"
#include "engine/CHeroSoulsRoundDef.h"

template void std::vector<CHeroSoulsRoundDef>::resize(unsigned int);
