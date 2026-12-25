// CRumbleDef::CRumbleDef() -- the constructor of the base class, the class table 0x0124273C, then the constructors of the two maps at +0x28 and +0x34
// Leaf: ??0CRumbleDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E1722, length 34 bytes.
// Identity: in Ego_r.pdb and FableWin.pdb the constructor is the compiler's own; Alloc 0x004E3290 jumps here after operator new.
// Callees: ??0CSubDefClassBase 0x0044C0C0, std::map<EQuakeStrength, float> 0x004DFAC5 (QuakeIntensities), std::map<EQuakeLength, float> 0x004DFAE3 (QuakeDurations).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_CRUMBLEDEF_MAPS
#define FABLE_RETAIL_CRUMBLEDEF_VIRTUALS
#include <new>
#include "fable_string.h"
#include "engine/NCreatureActionEvents.h"
#include "stlport/fable_map.h"
template <> std::map<EQuakeStrength, float>::map();   // 0x004DFAC5
template <> std::map<EQuakeLength, float>::map();     // 0x004DFAE3
#include "engine/CRumbleDef.h"
#pragma optimize("s", on)

// The compiler writes the constructor where an object is built; this helper is that place, nothing more (Fidelity: scaffolding, not retail).
namespace {
CRumbleDef* BuildOne(void* place) { return new (place) CRumbleDef; }
}
