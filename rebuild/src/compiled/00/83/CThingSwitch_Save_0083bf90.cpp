// CThingSwitch::Save(CCharString& out) -- append the switch's level-script text after CThingPhysical's: "TriggerRadius <r>;", "TriggeredByThing <name|NULL>;", "EnvironmentDef <def|NULL>;" and "TimeToChangeEnvironmentDef <t>;", each ending "\r\n"
// Leaf: ?Save@CThingSwitch@@UAEXAAVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0083BF90, length 592 bytes (virtual, `ret 4`).
// Callees: CThingPhysical::Save 0x006A4BA0 (non-virtual), CCharString::FormatDouble(long, double) 0x009A08B0 (__fastcall,
//   hidden result in ecx), operator+(const char*, const CCharString&) 0x0099F690, operator+(const CCharString&, const char*)
//   0x0099F600, operator+(const CCharString&, const CCharString&) 0x0099F570, CCharString::operator+= 0x0099F0A0,
//   CCharString(const char*, long) 0x0099EBF0, ~CCharString 0x0099EAE0, CBasicString<char>::operator==(const char*) 0x004115A0.
// Strings: "TriggerRadius " 0x01273068, "TriggeredByThing " 0x01273054, "EnvironmentDef " 0x01273044,
//   "TimeToChangeEnvironmentDef " 0x01273028, ";\r\n" 0x012353B8, "" 0x0122D70E, "NULL" 0x012393E4.
// Agent BEH20 (2026-12-06, PRIORITY beh20, the CThingPhysical cascade B): off the local model onto engine/CThingSwitch.h (retail
//   offsets TriggerRadius +0xD0 .. TriggerableObjectScriptName +0xE0; the header's sizeof 0xE8) with the new add-only
//   FABLE_RETAIL_CTHINGSWITCH_SAVE (the public override); the base call now binds Ego_r + FableWin ?Save@CThingPhysical@@MAEXAAVCCharString@@@Z
//   (protected; was the public UAE spelling). CThingSwitch derives from CThingGameObject, which has no Save of its own.
// Shape: the two name lines build their prefix as an explicit CCharString (0x0099F570 is CCharString + CCharString) and
//   pick `name == "" ? CCharString("NULL") : name`; the conditional temporaries are tracked by the ebx flag bits 1 and 2.
//   The inline CCharString::operator== has the null-block arm `strcmp(text, "") == 0` (the `repe cmpsb` against "").
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_SAVE_CALLED
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGSWITCH_SAVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_GFFLOATTOCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#include "fable_string.h"
#include "engine/fable_script_text.h"
#include "engine/CThingSwitch.h"

void CThingSwitch::Save(CCharString& out)
{
    CThingPhysical::Save(out);
    out += "TriggerRadius " + GFFloatToCharString(TriggerRadius, 6) + ";\r\n";
    out += CCharString("TriggeredByThing ") + (TriggerableObjectScriptName == "" ? CCharString("NULL") : TriggerableObjectScriptName) + ";\r\n";
    out += CCharString("EnvironmentDef ") + (EnvironmentDef == "" ? CCharString("NULL") : EnvironmentDef) + ";\r\n";
    out += "TimeToChangeEnvironmentDef " + GFFloatToCharString(TimeToChangeEnvironmentDef, 6) + ";\r\n";
}