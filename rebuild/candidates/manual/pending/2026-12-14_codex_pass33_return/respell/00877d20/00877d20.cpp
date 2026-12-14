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
