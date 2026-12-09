// CAIStateGroupBase::PeekWorldMap() const -- the world map of the world the brain's thing manager belongs to
// Leaf: ?PeekWorldMap@CAIStateGroupBase@@IBEABVCWorldMap@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FCFF0, length 16 bytes.
// Respell + header port (agent DEF70, 2026-12-09, run ora2; T3 nf290 line 0x008FCFF0): was the free stand-in
//   ?CAIStateGroupBase_PeekWorldMap@@YIPAVCWorldMap@@PAVCAIStateGroupBase@@@Z over row-local CInner / CMid models. Ego_r.pdb and
//   FableWin.pdb both spell it ?PeekWorldMap@CAIStateGroupBase@@IBEABVCWorldMap@@XZ (protected const, a const CWorldMap&); the
//   declaration is engine/CAIStateGroupBase.h's (FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS + _SPEECH block).
// Body: the same chain as the landed neighbour 0x008FD000 PeekThingSearchTools (PBrain->ThingManager +0x1C, CThingManager::PeekWorld()
//   +0x24), then CWorld's virtual PeekWorldMap() const (slot 13, +0x34, tail-jumped). Bytes unchanged.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_PEEKWORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CWORLD
#include "fable_string.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CThingManager.h"
#include "engine/CWorld.h"

const CWorldMap& CAIStateGroupBase::PeekWorldMap() const
{
    return PBrain->ThingManager->PeekWorld().PeekWorldMap();
}
