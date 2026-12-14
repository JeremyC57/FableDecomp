// CThingFilter_IsInQuestOrNullQuest::operator()(const CThing& thing) const -- true when the thing's section is the filter's quest section, "NULL" or empty
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A7C60, length 157 bytes, thiscall `ret 4`.
// Callees: Compare(const char*, const char*) @ 0x00411570 (__fastcall, the inlined CCharString equality),
//   CBasicString<char>::operator==(const char*) const @ 0x004115A0. Strings: "NULL" 0x012393E4, "" 0x0122D70E.
// Identity: Ego_r.pdb `??RCThingFilter_IsInQuestOrNullQuest@@QBE_NABVCThing@@@Z` (name set only); the filter
//   (one CCharString QuestSectionName, Ego_r) is bound with CThingFilter_OverlappingArea / _HasTC in the
//   CThingSearchTools instantiations that call this. The catalog's "CThingFilter_MatchesScriptName" is a
//   descriptive auto label.
// Layout: retail CThing SerialisationSectionName at +0x58 (Ego_r +0x68; the retail CThing is 0x10 smaller there:
//   interface map +0x44, see the landed TC readers), so a local model. CCharString = pointer to the shared
//   data block {chars, length, ...} (the landed CThingSwitch::Save 0x0083BF90 / OnThingWithScriptNameApplied
//   0x0083CC10 models).
// Shape: three inline CCharString equalities or-ed into an int-wide bool (`mov eax,1` / `xor eax,eax`): the
//   string == string form (same block, then both non-null with equal length and Compare() == 0), then two
//   string == literal forms whose null-block arm is the intrinsic `strcmp(text, "")` (`repe cmpsb`).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/006a7c60 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??RCThingFilter_IsInQuestOrNullQuest@@QBE_NABVCThing@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING_GETSERIALISATIONSECTIONNAME
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingFilter_IsInQuestOrNullQuest.h"
bool CThingFilter_IsInQuestOrNullQuest::operator()(const CThing& thing) const
{
    return thing.GetSerialisationSectionName()==QuestSectionName || thing.GetSerialisationSectionName()=="NULL" || thing.GetSerialisationSectionName()=="";
}
