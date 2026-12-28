// CTCDivineWrath::PerCreatureInfo::~PerCreatureInfo() -- the implicit destructor: Effect (+0xc), then ActualCreature
// Leaf: ??1PerCreatureInfo@CTCDivineWrath@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0078DF30; unreferenced in retail (no call, no data).
// Identity: Ego_r.pdb and FableWin.pdb list the record {+0 CIntelligentPointer<CThingCreatureBase> ActualCreature, +8 long, +0xc CIntelligentPointer<CThing>
//   Effect, ..} with a compiler-generated destructor (tpi_flags.py). It stands in the unit of CTCDivineWrath, with the constructor of the record 0x0078E300
//   (landed) after it; the next function 0x0078DF50 is the destructor of the map's pair, with the same body at +4.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CThing.h"
#define FABLE_RETAIL_CTCDIVINEWRATH_IMPLICIT_INFO_DTORS
#define FABLE_RETAIL_CTCDIVINEWRATH_CREATURE_MAP_PUBLIC
#include "engine/CTCDivineWrath.h"
namespace {
typedef CTCDivineWrath::MapOfCreaturesToPerCreatureInfo::value_type::second_type PerCreatureInfo;
// Fidelity: scaffolding, not retail: makes the compiler emit the implicit destructor.
void DestroyInfo(PerCreatureInfo* object) { object->~PerCreatureInfo(); }
}
