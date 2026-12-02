// CTavernGameDef::~CTavernGameDef() -- the compiler-generated destructor: destroy PrizeScores (+0x174) through the out-of-line
//   ~vector<CPrizeScoreDef> 0x004DF9CC, then the inline base chain down to CDefPointeeBase (its vftable store is the only one left) and
//   the out-of-line ~CResource 0x009FC550 as the tail jump
// Leaf: ??1CTavernGameDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E108C, thiscall. Identity: called by the scalar deleting destructors 0x004E2D54 (slot 0
//   of vtable 0x012424BC, RTTI .?AVCTavernGameDef@@) and 0x004E2D89 (CTavernGameShoveHaPennyDef : CTavernGameDef); Ego_r.pdb /
//   FableWin.pdb ??1CTavernGameDef@@UAE@XZ.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTAVERNGAMEDEF_PRIZESCORES_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "fable_string.h"
#include "engine/CTavernGameDef.h"
#pragma optimize("s",on)
// (the pragma follows the includes, F519-3: the header inline copies this TU emits keep the default optimisation)

// Emission harness (not a retail function): the class declares no destructor; a qualified call makes VC7.1 emit the implicit
// destructor's COMDAT, as the deleting destructors' calls do in retail.
void DestroyCTavernGameDef(CTavernGameDef* def)
{
    def->CTavernGameDef::~CTavernGameDef();
}
