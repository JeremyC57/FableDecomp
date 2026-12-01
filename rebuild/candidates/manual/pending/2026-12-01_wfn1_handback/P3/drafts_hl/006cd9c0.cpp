// Leaf: ?GetTerrainHeightAt@CGroundNavigatorExternalInterface@@UBEMABVC3DVector@@@Z
// WN1C wfn1 header-lane probe (2026-12-01): retail 0x006CD9C0 is `push v ; ecx = Creature (+4) ; call 0x004C79E0 ; mov ecx,eax ;
//   call 0x0063A300 ; ret 4` = Creature->PeekWorldMap().GetGroundSizeZAt(v): 0x004C79E0 is Ego_r.pdb / FableWin.pdb
//   ?PeekWorldMap@CThing@@IBEABVCWorldMap@@XZ (PROTECTED const; engine/CThing.h FABLE_RETAIL_CTHING_MOREACCESS) and 0x0063A300 is
//   ?GetGroundSizeZAt@CWorldMap@@QBEMABVC3DVector@@@Z (engine/CWorldMap.h). The call compiles only where CThing grants access.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWORLDMAP_HOVERQUEEN_QUERY_PASS23
#define FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CWorldMap.h"
#include "engine/CGroundNavigatorExternalInterface.h"
float CGroundNavigatorExternalInterface::GetTerrainHeightAt(const class C3DVector& v) const
{
    return reinterpret_cast<const CThing*>(Creature)->PeekWorldMap().GetGroundSizeZAt(v);
}
