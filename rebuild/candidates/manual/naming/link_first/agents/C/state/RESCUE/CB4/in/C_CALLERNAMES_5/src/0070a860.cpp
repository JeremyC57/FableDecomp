// public: struct std::_Rb_tree_iterator<struct std::pair<long const, class CEngineTextureDecal>> __thiscall std::map<long, class CEngineTextureDecal, struct std::less<long>, class std::allocator<struct 
// Leaf: ?find@?$_Rb_tree@JU?$pair@$$CBJVCEngineTextureDecal@@@std@@U?$_Select1st@U?$pair@$$CBJVCEngineTextureDecal@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCEngineTextureDecal@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJVCEngineTextureDecal@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJVCEngineTextureDecal@@@std@@@2@@2@ABJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0070A860; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF22_TINST_B1; best evidence, one source): the retail caller 0x0070A570 (CTCTextureDecal::PeekEngineDecals) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ??$find@J@?$_Rb_tree@JU?$pair@$$CBJVCEngineTextureDecal@@@std@@U?$_Select1st@U?$pair@$$CBJVCEngineTextureDecal....
// Model: the caller 0x0070A570's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 61ffd082fe).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#include "stlport/fable_map.h"
#include "engine/CEngineTextureDecal.h"

typedef std::_Rb_tree<long, std::pair<const long, CEngineTextureDecal>, std::_Select1st<std::pair<const long, CEngineTextureDecal> >, std::less<long>, std::allocator<std::pair<const long, CEngineTextureDecal> > > CEngineTextureDecalTree;
template CEngineTextureDecalTree::iterator CEngineTextureDecalTree::find(const long&);
