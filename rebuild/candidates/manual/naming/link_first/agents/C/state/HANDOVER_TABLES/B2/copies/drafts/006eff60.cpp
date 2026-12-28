// CDefendingCombatantInfo::CProng::CProng(const CProng&) -- out-of-line copy constructor of a combat-ring prong: Blocked flag, the byte-packed prong vector, the blockage timer and the occupier pointer
// Leaf: ??0CProng@CDefendingCombatantInfo@@QAE@ABV01@@Z
// Retail: Fable.exe @ 0x006EFF60, 77 bytes, `ret 4`, returns this; called by CCombatRing::CCombatRing 0x006EC380 (landed, which names
//   this address as CProng's copy ctor) and the vector<CProng> growth paths.
// Callees: CBaseIntelligentPointer ctor 0x00A01B10, GetPItem 0x00A01B50, SetPItem 0x00A01B90 (inline CIntelligentPointer<CThingCreatureBase>
//   copy constructor, vtable 0x0123E7D8).
// Layout (Ego_r.pdb, as in the landed CCombatRing model): Blocked +0, C3DVector Prong +1 (byte-packed head), ProngBlockageTimer +0x10,
//   POccupier +0x14; sizeof 0x1C.
// Form: the shared headers instead of row-local models.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32   // ??_G 0x004D6915 is size code in Fable.exe, this unit is speed code
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#include "stlport/fable_containers.h"
#include "engine/CDefendingCombatantInfo.h"
typedef CDefendingCombatantInfo::CProng CProng;
// scaffolding, not retail: this instantiation only makes the compiler emit the implicit constructor
template void std::_Construct<CProng, CProng>(CProng*, const CProng&);
