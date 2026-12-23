// CFireEffectCreationSet::~CFireEffectCreationSet() -- the implicit destructor: the ContainmentMap tree's destructor at +0x08, then ~CInitBaseClass
// Leaf: ??1CFireEffectCreationSet@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0A1F, 19 bytes, compiled for size.
// Identity: called by ??_GCFireEffectCreationSet 0x004E0A32 and by the deleting destructor of CFlammableDef 0x004E2869, which already binds this name.
//   It stores no class table, so the destructor is the implicit one. Was the stand-in FableDestVal_004e0a1f.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_COMPARE_FRIEND
#define FABLE_RETAIL_CFIREEFFECTCREATIONSET_CTOR_DECL
#include "engine/CFireEffectCreationSet.h"
// The set's destructor expands ~map (retail: the tree destructor 0x004DD470 is called directly). The declaration below keeps the object from holding
//   the 5-byte ~map as a copy of its own; retail has that function at 0x004DF98D.
extern template std::map<CDefString, long, CCompareDefString<long> >::~map();
#pragma optimize("s", on)
namespace {   // Fidelity: scaffolding, not retail (never called): one local object makes VC7.1 emit the implicit destructor
void DropOne() { CFireEffectCreationSet set; }
}
