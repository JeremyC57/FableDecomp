// NScript::CV_BeardyBaldyScript::WatchForNewTash() -- once phase 3's requirements are complete or a new beard was acquired, flag AcquiredNewTash and AllHairChanged every time the hero's moustache type changes
// Leaf: ?WatchForNewTash@CV_BeardyBaldyScript@NScript@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E502E0, 221 bytes.
// Identity: Ego_r.pdb + FableWin.pdb ?WatchForNewTash@CV_BeardyBaldyScript@NScript@@QAEXXZ (tier 1b: bound by landed callers); declared by the
//   shared opt-in FABLE_RETAIL_CV_BEARDYBALDYSCRIPT_MAIN_PASS27.
// Callees: CCharString() 0x0099E4B0 / ~CCharString 0x0099EAE0; CScriptBase::IsActiveThreadTerminating 0x00CB7940;
//   CGameScriptInterface NewScriptFrame (slot 7), MsgOnHeroHairTypeChanged(EClothingCoversArea, CCharString&) (slot 46, +0xb8,
//   0x00893C00) through Game +0x40.
// Layout (engine/CV_BeardyBaldyScript.h): Phase3RequirementsComplete +0x54, AcquiredNewBeard +0x65, AcquiredNewTash +0x66, AllHairChanged +0x67.
#include "fable_compiler.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CV_BEARDYBALDYSCRIPT_MAIN_PASS27
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CV_BeardyBaldyScript.h"
#include "engine/CGameScriptInterface.h"

// EClothingCoversArea: the enumerators as Ego_r.pdb spells them (LF_ENUM `EClothingCoversArea`, W4EClothingCoversArea@@); the shared
//   fable_nscript_forward.h declares the enum and leaves the enumerators to the row.
enum EClothingCoversArea {
    COVERS_BODY_AREA_NULL = 0, COVERS_BODY_AREA_FEET = 1, COVERS_BODY_AREA_LEGS = 2, COVERS_BODY_AREA_ARSE = 4, COVERS_BODY_AREA_BODY = 8,
    COVERS_BODY_AREA_HEAD = 16, COVERS_BODY_AREA_ARMS = 32, COVERS_BODY_AREA_HANDS = 64, COVERS_BODY_AREA_FACE = 128,
    COVERS_BODY_AREA_MOUSTACHE = 256, COVERS_BODY_AREA_HORN = 512
};

void NScript::CV_BeardyBaldyScript::WatchForNewTash()
{
    CCharString hair;
    while (!(Phase3RequirementsComplete || AcquiredNewBeard)) {   // WAIT_UNTIL(Phase3RequirementsComplete || AcquiredNewBeard)
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    while (!IsActiveThreadTerminating()) {
        while (!Game->MsgOnHeroHairTypeChanged(COVERS_BODY_AREA_MOUSTACHE, hair)) {   // WAIT_UNTIL(hair type changed)
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        AcquiredNewTash = true;
        AllHairChanged = true;
        Game->NewScriptFrame();
    }
}