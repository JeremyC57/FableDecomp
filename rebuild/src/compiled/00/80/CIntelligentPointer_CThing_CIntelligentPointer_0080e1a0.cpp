// `anonymous namespace'::CIsFirstElementEqualTo::CIsFirstElementEqualTo(const CIntelligentPointer<CThing>& value) -- the predicate holds a copy of the given pointer (base constructor, table 0x01238C6C, SetPItem of the other's item)
// Leaf: ??0CIsFirstElementEqualTo@?A0x41ace303@@QAE@ABV?$CIntelligentPointer@VCThing@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0080E1A0, 37 bytes. No direct caller: CTCDExplosion::FrameUpdate 0x0080D750 expands it.
// Name: FableWin.pdb and Ego_d.pdb, only in tcd_explosion.obj; class record in Ego_r.pdb and FableWin.pdb. The same bytes as CIntelligentPointer<CThing>'s
//   copy constructor 0x004A9730, which has 19 callers; this one had that name before.
// Which of the two constructors stands here: see 0x0080DEC0.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "engine/CIsFirstElementEqualTo.h"

#include <new>
// Fidelity: scaffolding, not retail (called by the test only): the class is local to its file, so a user has to stand here for the constructor to be written.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
void* Make_CIsFirstElementEqualTo(void* to, const CIntelligentPointer<CThing>& value) { return new (to) CIsFirstElementEqualTo(value); }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
