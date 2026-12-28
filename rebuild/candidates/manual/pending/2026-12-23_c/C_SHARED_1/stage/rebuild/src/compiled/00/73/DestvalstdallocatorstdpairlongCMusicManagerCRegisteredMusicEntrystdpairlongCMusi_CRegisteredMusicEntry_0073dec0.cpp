// std::_Destroy<CIcicleData>(CIcicleData*) -- STLport 4.6 _construct.h `_Destroy(_Tp* __pointer) { __pointer->~_Tp(); }` with the implicit
//   destructor of NCreatureMode::CModeIceTrollGroundSmashIcicleAssault::CIcicleData expanded in place
// Leaf: ??$_Destroy@VCIcicleData@CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@@std@@YIXPAVCIcicleData@CModeIceTrollGroundSmashIcicleAssault@NCreatureMode@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073DEC0, the pointer in ecx (the /Gr TU's __fastcall); unreferenced in retail (no call, no data).
// Identity: Ego_r.pdb and FableWin.pdb list the record {+0 CIntelligentPointer<CThing> PEffect, +8 CIntelligentPointer<CThing>
//   PTrap, two longs, C3DVector} with a compiler-generated destructor (tpi_flags.py); no other class of Ego_r has pointers at exactly +0 and +8.
//   Same bytes as the destructor 0x0073CF70; retail folds no equal bodies. Emission order of the unit: ~T 0x0073CF70, ??_G 0x0073D770, then this.
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL         // the /Gr TU's _construct.h _Destroy as a __fastcall COMDAT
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

template void __fastcall std::_Destroy<CIcicleData>(CIcicleData*);
