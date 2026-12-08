// CGameCameraManager::SwitchIntoScriptedControl() -- hand the camera to a new scripted-control mode over the pending script module.
// Leaf: ?SwitchIntoScriptedControl@CGameCameraManager@@AAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x0069E3D0, 134 bytes (incl. padding), thiscall, `ret`.
// Name (NFB12 run cam, 2026-12-08; acctB_b12b14, NAME_FIXES_QUEUE): FableWin.pdb 0x022002F0 ?SwitchIntoScriptedControl@CGameCameraManager@@AAEXXZ
//   (one PDB name set: Ego_r.pdb expands it); was the propagated label ?OnCreate@CCombatSequence_WillLightning@@QAEXXZ (the real OnCreate is
//   Ego_r 0x0092F660). Retail keeps this out-of-line copy of the helper that UpdateTransitions 0x0069A2A0 and SetScriptedCameraMode 0x00699E60
//   expand; their landed text is the body here.
// Port (NFB12 run cam): the row-local CCombatSequence_WillLightning / CCameraMode_0069dfe0 / CCountedPointer / SCountBlock models replaced by the
//   shared engine/CGameCameraManager.h (FULL + SCRIPTEDCONTROL), engine/NCameraModes_CScriptedControl.h and engine/CCountedPointer.h, the opt-ins
//   of the landed 0x0069A2A0 / 0x00699E60. Callees now bind their PDB spellings: CScriptedControl ctor 0x0069DFE0, CCountedPointer<CBase>::Reset
//   0x0069C2F0 (FABLE_RETAIL_CCOUNTEDPOINTER_RESET_NOINLINE: the visible noinline Reset keeps the count block cached in esi across the call, as
//   the old row's earlier auto_inline(off) Reset did), SetCameraMode 0x00697E20, DEFAULT_CAMERA_MODE_DEF 0x013BA8D8.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_NOINLINE
#define FABLE_RETAIL_CCAMERA_CTORS
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_CTOR
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_CGAMECAMERAMANAGER_SCRIPTEDCONTROL
#define FABLE_RETAIL_CGAMECAMERAMANAGER_UPDATETRANSITIONS
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_SCRIPT_MODULE_SPLINE_UPDATE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VTABLE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_POINTTYPES
#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTEDCONTROL_ONINITDIE
#define FABLE_RETAIL_NCAMERAMODES_CSTRINGANDCAGEBASE_ONINITDIE
#define FABLE_RETAIL_NCAMERAMODES_CSTRINGANDCAGE_CONSTRUCT
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CONST_FRONT
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CGameCameraManager.h"
#include "engine/NCameraModes_CBase.h"
#include "engine/NCameraModes_CScriptedControl.h"
#include "engine/NCameraModes_CStringAndCage.h"
#include "engine/CTCCameraPointGeneralCase.h"


namespace { extern CDefPointer<const CCameraModeDef> DEFAULT_CAMERA_MODE_DEF; }   // 0x013BA8D8

void CGameCameraManager::SwitchIntoScriptedControl()
{
    CCountedPointer<NCameraModes::CBase> scripted_control;
    scripted_control.Reset(new NCameraModes::CScriptedControl(*this, DEFAULT_CAMERA_MODE_DEF, PPendingScriptModule));
    SetCameraMode(scripted_control);
}
