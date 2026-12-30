// STLport map destructor of map<EHitLocationCodelet, function>: the lower address of the pair is the tree, the higher the map, as in the ten named pairs (0x00553C00 / 0x00553F20, ...).
// Leaf: ??1?$map@W4EHitLocationCodelet@@P6IXAAVCThing@@ABVCHitParameters@@@ZU?$less@W4EHitLocationCodelet@@@std@@V?$allocator@U?$pair@$$CBW4EHitLocationCodelet@@P6IXAAVCThing@@ABVCHitParameters@@@Z@std@@@5@@std@@QAE@XZ
// Naming (R1, 2026-12-24): the self was ??1CRetailTree_erase00817280@@QAE@XZ.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00817FB0, oracle length 66 bytes.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#include "stlport/fable_map.h"
class CThing;
class CHitParameters;
enum EHitLocationCodelet { };
template std::map<EHitLocationCodelet, void (__fastcall*)(CThing&, const CHitParameters&) >::~map();
