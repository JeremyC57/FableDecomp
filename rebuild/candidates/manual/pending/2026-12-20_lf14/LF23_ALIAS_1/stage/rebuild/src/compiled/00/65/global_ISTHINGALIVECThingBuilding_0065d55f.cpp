// bool __fastcall IS_THING_ALIVE<class CThingSoundEmitter *>(class CThingSoundEmitter *const &)
// Leaf: ??$IS_THING_ALIVE@PAVCThingSoundEmitter@@@@YI_NABQAVCThingSoundEmitter@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065D55F; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_1; best evidence, one source): the retail caller 0x006B3B80 (CEnvironment::LightingFlash) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling @FableIsAlive_65d55f@4.
// Model: the caller 0x006B3B80's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 1f209eb7c7).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x0065C781 binds this address as ?IS_THING_ALIVE@@YI_NABQAVCThingSoundEmitter@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CENVIRONMENT
#define FABLE_RETAIL_CENVIRONMENT_THEMESTACKS
#define FABLE_RETAIL_CENVIRONMENT_DEFAULTTHEME
#define FABLE_RETAIL_CENVIRONMENT_RAINSTRENGTH
#define FABLE_RETAIL_CENVIRONMENT_LIGHTINGFLASH
#define FABLE_RETAIL_CENVIRONMENT_WEATHERSCALERS
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SAMPLEBANK_WORLDSEED
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHINGSOUNDEMITTER_SOUNDEMITTER
#define FABLE_RETAIL_CTHINGSOUNDEMITTER_CREATE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CEnvironment.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCVolumeContainmentTracker.h"
#include "engine/CThingSoundEmitter.h"
#include "engine/CSoundInit.h"
#include "engine/CASoundManager.h"
#include "engine/GFFloatRandom.h"
#include "engine/GFGetTime.h"
#include "engine/ThingAlive.h"

template bool __fastcall IS_THING_ALIVE<CThingSoundEmitter *>(CThingSoundEmitter *const &);
