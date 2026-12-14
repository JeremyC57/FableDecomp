// CGameCameraManager::Update() -- update camera state for a live observed thing, retaining current view on a single cut
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming (NFB12 run cam, 2026-12-08; acctB_b12b14, NAME_FIXES_QUEUE 14439): callee 0x0069A2A0 respelt from the stand-in
//   ?UpdateMode@CGameCameraManager@@QAEXXZ to ?UpdateTransitions@CGameCameraManager@@AAEXXZ (Ego_r.pdb 0x006C1560 / FableWin.pdb 0x021FE250,
//   private; B's landed self of 0x0069A2A0): a rename inside the row-local model, no layout or byte change.
// Retail0069B790 184bytes. Actual donor manager header retained; native CTools shrinks4, lists shrink4 each.
// Naming (NF157, 2026-11-20; PRIORITY q3987): the local stand-in `struct CCameraBase { void FrameUpdate(); }` removed; CurrentMode (+0x98, the
//   CCountedPointer<NCameraModes::CBase> data pointer) now points at the shared engine/NCameraModes_CBase.h class, whose NF157 opt-in
//   FABLE_RETAIL_NCAMERAMODES_CBASE_FRAMEUPDATE declares Ego_r.pdb 0x008459B0 / FableWin.pdb 0x02883CC0 ?FrameUpdate@CBase@NCameraModes@@QAEXXZ
//   (0x0084DC10; was ?FrameUpdate@CCameraBase@@QAEXXZ). In place: the row's local CGameCameraManager model keeps its other members.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   0069B6F0
//   00699670
//   00697760
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0069b790 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ?Update@CGameCameraManager@@UAEXXZ
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_HEIGHTLIMITS_PASS24
#define FABLE_RETAIL_CGAMECAMERAMANAGER_UPDATETRANSITIONS
#define FABLE_RETAIL_CGAMECAMERAMANAGER_SCRIPTEDCONTROL
#define FABLE_RETAIL_NCAMERAMODES_CBASE_FRAMEUPDATE
#define FABLE_RETAIL_CAMERA_UPDATE_PASS33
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
#include "engine/CThingGameObject.h"
#include "engine/NCameraModes_CBase.h"

void CGameCameraManager::Update()
{
    if (PObservedThing.Get() && !PObservedThing.Get()->IsDead()) {
        UpdatePrepareFlags();
        UpdateTransitions();
        UpdateCleanupFlags();
        OldCamera = Camera;
        UpdateHeightLimits();
        CamTools.FrameUpdate();
        CurrentMode->FrameUpdate();
        UpdateCreatureControlAngleXY();
        UpdateRightStickLookAround();
        UpdateEarthquake();
        CameraValidationCheck();
        if (SingleCut) {
            OldCamera = Camera;
            SingleCut = false;
        }
    } else {
        OldCamera = Camera;
    }
}
