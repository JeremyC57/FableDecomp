// NCreatureMode::CModeIceTrollGroundSmashIcicleAssault::CIcicleData::~CIcicleData() -- the implicit destructor: PTrap (+8), then PEffect
// Leaf: ??1CIcicleData@CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073CF70; unreferenced in retail (no call, no data).
// Identity: Ego_r.pdb and FableWin.pdb list the record {+0 CIntelligentPointer<CThing> PEffect, +8 CIntelligentPointer<CThing>
//   PTrap, two longs, C3DVector} with a compiler-generated destructor (tpi_flags.py); no other class of Ego_r has pointers at exactly +0 and +8.
//   The unit is that of CTCCreatureModeManager, which holds the modes. 0x0073D770 is the ??_G and 0x0073DEC0 the _Destroy of the same class.
#define FABLE_RETAIL_ICICLE_ASSAULT_PASS30
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CSNOWTROLLDEF
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CIntelligentPointer.h"
#include "engine/NCreatureMode_CModeIceTrollGroundSmashIcicleAssault.h"
typedef NCreatureMode::CModeIceTrollGroundSmashIcicleAssault::CIcicleData CIcicleData;
namespace {
// Fidelity: scaffolding, not retail: makes the compiler emit the implicit destructor.
void DestroyIcicle(CIcicleData* object) { object->CIcicleData::~CIcicleData(); }
}
