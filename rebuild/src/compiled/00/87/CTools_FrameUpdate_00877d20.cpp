// NCameraModes::CTools::FrameUpdate() -- rescans the things around the camera: clears ScanThings and refills it with every game object in the 20x20 world-square box centred on the camera's (integer) world position
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Member accesses x/y/z respelled to the PDB X/Y/Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00877D20, length 106 bytes, `ret`. Called from
// CGameCameraManager::Update (0x0069B7E9) on CamTools at +0x78, so the catalog class is right.
// Callees: __ftol2 @ 0x00BFEA70 (x2), the ScanThings vector's erase(first, last) @ 0x00738D70 (inline clear()),
// CThingSearchTools::GetAllThingsInRoughArea<CThingGameObject const, vector<CIntelligentPointer<CThing const> >,
// CThingFilter_None> @ 0x008786E0.
// Layout (Ego_r.pdb, retail agrees): NCameraModes::CTools: CameraManager +0x00, ScanThings +0x04; CGameCameraManager: Camera
// (CCamera, WorldPosition first) +0x04, World +0x74; CWorld::PThingSearchTools +0x20.
// Shape: the search tools pointer is read first (a named local), the box is a C2DBoxI temporary built from the
// two truncated coordinates, the filter an empty object in the frame.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00877d20 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ?FrameUpdate@CTools@NCameraModes@@QAEXXZ
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_CGAMECAMERAMANAGER_CONST_ACCESSORS
#define FABLE_RETAIL_CGAMECAMERAMANAGER_EARTHQUAKE_PASS26
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_SCAN_THINGS_PASS30
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_ROLLING_AVERAGE
#define FABLE_RETAIL_CAMERA_TOOLS_FRAME_PASS33
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_ORIGINAL_FOUR_COORD_CTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/CGameCameraManager.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingFilter_None.h"

void NCameraModes::CTools::FrameUpdate()
{
    const CThingSearchTools& search = CameraManager.GetWorld().PeekThingSearchTools();
    const C3DVector& position = CameraManager.GetCamera().PeekWorldPos();
    long x = (long)position.X;
    long y = (long)position.Y;
    C2DBoxI box(x - 10, y - 10, x + 10, y + 10);
    ScanThings.clear();
    CThingFilter_None filter;
    search.GetAllThingsInRoughArea<const CThingGameObject>(box, filter, ScanThings);
}
