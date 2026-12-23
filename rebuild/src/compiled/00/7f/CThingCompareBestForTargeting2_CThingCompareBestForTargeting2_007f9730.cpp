// CThingCompare_BestForTargeting2::CThingCompare_BestForTargeting2(const CThingCompare_BestForTargeting2& other) -- copy the targeting comparator (hero, vector comparator, enemy preference)
// Leaf: ??0CThingCompare_BestForTargeting2@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F9730, 85 bytes.
// Identity: PDB CThingCompare_BestForTargeting2 (0x34 bytes) = Hero (CThing*) +0, VectorCompare
//   (CVectorCompare_BestForTargeting: AnchorPos, PreferredLine (C3DVector), AngleCompare, SqrDistCompare,
//   OverrideShortDistanceFactor, OverrideShortDistanceFalloff, CompareInXYPlane (bool)) +4, EnemyPreferenceFactor +0x30.
//   Called (by value copies of the comparator) from 14 sites in the targeting code (0x007FA276..0x0080C080).
// Shape: compiler-generated: the type records of Ego_r.pdb and FableWin.pdb flag this constructor so (method attributes 0x103). The class of the shared header
//   declares none; this is the one the compiler makes when the comparator goes by value.
//   Every word goes through edx in member order, the trailing bool as a byte.
#define FABLE_RETAIL_C3DVECTOR
#include <new>
#include "engine/C3DVector.h"
#include "engine/CThingCompare_BestForTargeting2.h"
namespace {   // Fidelity: scaffolding, not retail (never called): makes VC7.1 emit the class's own copy constructor (this row) out of line
void EmitCopy(void* to, const CThingCompare_BestForTargeting2& from) { new (to) CThingCompare_BestForTargeting2(from); }
}
