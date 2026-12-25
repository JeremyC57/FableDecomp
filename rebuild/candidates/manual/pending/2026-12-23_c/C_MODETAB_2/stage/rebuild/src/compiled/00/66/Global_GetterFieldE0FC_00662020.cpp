// CThingCreatureBase::GetStunnedParticleIndex() const -- returns the creature def's StunnedParticle (CThingCreatureDef +0xFC; Ego_r +0x104)
// Leaf: ?GetStunnedParticleIndex@CThingCreatureBase@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00662020, 13 bytes, thiscall: `mov eax,[ecx+0E0h] ; mov eax,[eax+0FCh] ; ret`.
// Name (account C, 2026-12-24): Ego_r.pdb / FableWin.pdb. In both PDBs the function stands right before GetStunnedHealthThreshold and GetStunnedTimeSeconds; in Fable.exe those two are 0x00662030 and 0x00662040.
//   GetDazedParticleIndex, which stands before GetDazedHealthThreshold in the PDBs, has the same bytes (the def has one index only) and no address of its own in Fable.exe. Was ?Getter_FieldE0_FC@@YIIPBUGetter_FieldE0_FC_OuterOverlay@@@Z on an overlay type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREDEF_MEMBERS
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETSTUNNEDPARTICLEINDEX
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CThing.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
#include "engine/EMovementType.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingCreatureDef.h"

long CThingCreatureBase::GetStunnedParticleIndex() const
{
    return PDef->StunnedParticle;
}
