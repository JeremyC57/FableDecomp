// Grade: RELOCATION_MATCH (Fable landing 2026-10-19 after the Codex review hold: test uses a local Tree::clear; propagated CWound::Kill name contradicted by its own comment)
// QuadricOptimiserInternals::COptimisedVertex::~COptimisedVertex() -- destroy the three STLport tree members in reverse
//   declaration order: PairContractions, Groups, then FaceList's index set; each clears its nodes, resets the header
//   links and count, and frees the header node
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD7400, 197 bytes.
// Leaf: ??1COptimisedVertex@QuadricOptimiserInternals@@QAE@XZ
// Identity: the scalar deleting destructor at 0x00AD79C0 calls it, the COptimisedVertex vector helpers around it destroy
//   elements with it, and its three trees sit exactly where the PDB COptimisedVertex members land in the retail layout
//   (FaceList +0x84, Groups +0x9c, PairContractions +0xa8; PDB +0x84/+0xa0/+0xb0 with 16-byte trees, retail trees are
//   12 bytes). The manifest name "CWound::Kill" is propagated.
// Callees: each tree's recursive node erase -- set<ulong> 0x004CF810, map<ulong,float> 0x00AD14E0,
//   map<ulong,CContractionReference> 0x00AD5240 (labels propagated) -- and the CRT free import 0x00BFEA14.
// Layout: the shared engine/QuadricOptimiserTypes.h.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY           // 0x004CF810 0x00AD14E0 0x00AD5240
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_GROUPS
#define FABLE_RETAIL_QUADRIC_PERFORMSUBCONTRACTION
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION
#include "engine/QuadricOptimiserTypes.h"
namespace QuadricOptimiserInternals {
COptimisedVertex::~COptimisedVertex()
{
}
}
