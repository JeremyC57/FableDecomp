// CTCPhysicsBase::UpdateCollisionGroundIneractions(const C3DVector& pos) -- tell the parent thing it touched the ground (collision kind 3) at pos, with the world map's ground face normal there
// Retail: Fable.exe (TLC, VC7.1) @ 0x006AFF00, 63 bytes (the misspelt name is the catalog's).
// Callees: 0x00686A70 (this-ignoring member returning g_pMainGameComponent->+0x24, the world; manifest "CViewBase::GetDisplayEngine",
//   propagated), the world's virtual slot 12 (+0x30) = its world map (0x006AF620 is the same chain out of line),
//   CWorldMap::GetGroundFaceNormalAt @ 0x0063AB10 (C3DVector by hidden pointer), the thing's virtual slot 41 (+0xa4).
// Layout: engine/CTCPhysicsBase.h (+0x04 the parent thing).
// Shape: the thing is read into a local BEFORE the world call (esi); OnCollision's last argument (0, the other thing) is pushed
//   first, then the nested call's arguments (pos, &result) before the world-map virtual is called (VC evaluates the object expression
//   after the arguments).
// Name fix (agentNF23, queue land1011cy): 0x0063AB10 is ?GetGroundFaceNormalAt@CWorldMap@@QBE?AVC3DVector@@ABV2@@Z (Ego_r 0x006E7420 /
//   FableWin 0x024A4450, `ret 8`: hidden result + position only), declared by engine/CWorldMap.h; the `push 0` belongs to
//   CThing::OnCollision(ECollideType, const C3DVector&, const C3DVector&, CThing*) (Ego_r / FableWin ?OnCollision@CThing@@UAEXW4ECollideType@@ABVC3DVector@@1PAV1@@Z).
//   Was GetGroundFaceNormalAt(const C3DVector&, long) (QAE, an extra argument).
// Leaf: ?UpdateCollisionGroundIneractions@CTCPhysicsBase@@QAEXABVC3DVector@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// NF556 (2026-11-30): onto engine/CTCPhysicsBase.h (FABLE_RETAIL_CTCPHYSICSBASE_IMPULSE declares the public member, line 289) with the shared
//   CTCBase (GetWorld, GetParentThing), CWorld (slot 12 GetWorldMap, as the landed 0x006AF620), CWorldMap (GetGroundFaceNormalAt) and CThing
//   (OnCollision, ECollideType COLLIDE_TYPE_MAP = 3) headers: self Ego_r.pdb / FableWin.pdb ?UpdateCollisionGroundIneractions@CTCPhysicsBase@@QAEXABVC3DVector@@@Z,
//   the spelling the landed caller 0x00725500 binds here (was the CTCPhysicsBase_Methods stand-in and the row-local CWorld / CThing slot views).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_IMPULSE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_GROUNDFACENORMAL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#include "engine/ETCInterfaceType.h"
#include "engine/ECollideType.h"
#include "engine/CThing.h"
#include "engine/C3DVector.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"

void CTCPhysicsBase::UpdateCollisionGroundIneractions(const C3DVector& pos)
{
    CThing& thing = GetParentThing();
    thing.OnCollision(COLLIDE_TYPE_MAP, pos, GetWorld().GetWorldMap().GetGroundFaceNormalAt(pos), 0);
}
