// std::map<EObjectAugmentationType, CDefString>::map() -- STLport 4.6 map default constructor: the tree constructor with empty less / allocator temporaries
// Leaf: ??0?$map@W4EObjectAugmentationType@@VCDefString@@U?$less@W4EObjectAugmentationType@@@std@@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCDefString@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DF8AD, 25 bytes, thiscall, plain `ret`, /Os (frame; both empty temporaries share the slot [ebp-1]; returns this).
// Type: Members: CObjectAugmentationsDef::InitSounds +0x58 and LoopingSounds +0x64; caller 0x004EBBA3. The member has this type in Ego_r.pdb.
// Name: STLport 4.6 _map.h `map() : _M_t(_Compare(), allocator_type()) {}`; FableWin.pdb has the name too.
// Callee: the tree constructor 0x004DD301.
// Model: the landed 0x00453554 form (map<EDamageAttribute, float>).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_map.h"
#include "engine/CDefString.h"
#include "engine/EObjectAugmentationType.h"
template std::map<EObjectAugmentationType, CDefString, std::less<EObjectAugmentationType>, std::allocator<std::pair<EObjectAugmentationType const, CDefString> > >::map();
