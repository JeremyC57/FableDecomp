// CThingCreatureBase::GetEyeGraphic() const -- returns the creature definition's EyeGraphic (a reference into the def)
// Leaf: ?GetEyeGraphic@CThingCreatureBase@@QBEABVCEngineGraphic@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00662160, 12 bytes, thiscall: `mov eax,[ecx+0E0h] ; add eax,10Eh ; ret`.
// Names (wfn4 C-DOSIZEOF; was ?DoSizeof@CVertexBufferWin32@@QAEKXZ on a row-local 0xE4-byte view, a wrong label: one retail address,
//   one name, and 0x00A63140 is the PDB DoSizeof): Ego_r.pdb 0x0053CFE0 + FableWin.pdb 0x01D9C5F0
//   ?GetEyeGraphic@CThingCreatureBase@@QBEABVCEngineGraphic@@XZ. Both PDBs list it between MakeNoise and GetCombatType, as retail
//   0x00662110 / 0x00662160 / 0x00662170. The body is the address of PDef's EyeGraphic (+0x10E, Ego_r +278 less the retail shift;
//   engine/CThingCreatureDef.h); the only caller is CTCLook 0x0075430D. Same shape as the landed sibling 0x00662010 GetProperty.
#define FABLE_RETAIL_CTHINGCREATUREDEF_MEMBERS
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
#define FABLE_RETAIL_CTHINGCREATUREBASE_EYEGRAPHIC_PASS24
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CThing.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
#include "engine/EMovementType.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingCreatureDef.h"
const CEngineGraphic& CThingCreatureBase::GetEyeGraphic() const
{
    return PDef->EyeGraphic;
}
