// Leaf: ?GetThemeHeightAt@CGroundNavigatorExternalInterface@@UBEMABVC3DVector@@@Z
// CGroundNavigatorExternalInterface::GetThemeHeightAt(const C3DVector&) const -- the theme height of the navigating creature's world map at a position
// Retail: Fable.exe (TLC, VC7.1) @ 0x006CD9E0, 23 bytes: `mov eax,[esp+4] ; mov ecx,[ecx+4] ; push eax ; call 0x004C79E0 ;
//   mov ecx,eax ; call 0x0063A390 ; ret 4`, i.e. Creature->PeekWorldMap().GetThemeSizeZAt(pos).
// Callees: 0x004C79E0 ?PeekWorldMap@CThing@@IBEABVCWorldMap@@XZ (landed self; Ego_r + FableWin + Ego_d, protected const `IBE`; Ego_r order
//   GetWorldMap / PeekWorldMap / PeekPlayerManager = retail 0x004C79D0 / 0x004C79E0 / 0x004C79F0) and 0x0063A390
//   ?GetThemeSizeZAt@CWorldMap@@QBEMABVC3DVector@@@Z (landed self; Ego_r + FableWin order GetGroundSizeZAt, GetThemeSizeZAt = retail 0x0063A300, 0x0063A390).
// Naming plan 3 kit o01 (n08 F1, owner 2026-12-15 "Allow, with proof"): was `Creature->Lookup(pos)->GetHeight()` on the row-local stand-ins
//   CThingCreatureBase::Lookup / CTerrainResult::GetHeight. PeekWorldMap is protected, so CThing names this class a friend
//   (engine/CThing.h, FABLE_RETAIL_CTHING_FRIEND_CGROUNDNAVIGATOREXTERNALINTERFACE): the PDB proves the access letter, the retail call at
//   0x006CD9E8 shows the non-member call; PDBs carry no friend records.
#define FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_FRIEND_CGROUNDNAVIGATOREXTERNALINTERFACE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_LINESEGMENT   // declares the public GetThemeSizeZAt (0x0063A390) with its protected line-segment neighbours; declarations only
#include "fable_string.h"
#include "engine/CGroundNavigatorExternalInterface.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CWorldMap.h"

float CGroundNavigatorExternalInterface::GetThemeHeightAt(const C3DVector& pos) const
{
    return Creature->PeekWorldMap().GetThemeSizeZAt(pos);
}
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Member accesses x/y/z respelled to the PDB X/Y/Z.
// Flatten route (flatten_pilot v4, NF324): CGroundNavigatorExternalInterface_GetThemeHeightAt -> CGroundNavigatorExternalInterface::GetThemeHeightAt, the RTTI-placed PDB member; class model: engine/CGroundNavigatorExternalInterface.h under FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL.
