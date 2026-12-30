// CTCHaste::StatRegisterClass() -- switch the CTCHaste action-speed override off (-1.0f)
// Leaf: ?StatRegisterClass@CTCHaste@@SIXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007fffa0, 11 bytes, static, no arguments.
// Identity: CTCHaste::StatRegisterClass of Ego_r.pdb and FableWin.pdb (the call order of Init_RegisterGameComponents), a static function at the head of the CTCHaste code (0x007FFFA0, before CTCHaste::GetActionSpeedMultiplier 0x007FFFB0) called directly from Init_RegisterGameComponents 0x004EE23F (call at 0x004EE277); it stores -1.0f into ?g_ActionSpeedMultiplierOverride@@3MA 0x013BAF18 (bound by the landed GetActionSpeedMultiplier, which reads it at 0x007FFFC0/0x007FFFD3).
// Label correction: the catalog's `$E2` is propagated by shape; a compiler dynamic initializer has internal linkage and
//   sits in .text$yc at the end of .text, while this body is in its module's code and is called directly from another TU.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHASTE_STATREGISTERCLASS_ONE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBase.h"
#include "engine/CTCHaste.h"

extern float g_ActionSpeedMultiplierOverride;                  // 0x013BAF18, landed spelling (read by CTCHaste::GetActionSpeedMultiplier)
void __fastcall CTCHaste::StatRegisterClass()
{
    g_ActionSpeedMultiplierOverride = -1.0f;
}
