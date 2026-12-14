// CThingSearchTools::GetPFirstThing<CThingFilter_HasScriptName, CThing>(const CThingFilter_HasScriptName& filter, CThing** out) const -- the first scan-visible thing passing the filter
// Retail: Fable.exe (TLC, VC7.1) @ 0x0056D050, 99 bytes, thiscall, `ret 8`.
// Identity (proven): the filter callee 0x006A7E30 is bound ??RCThingFilter_HasScriptName@@QBE_NABVCThing@@@Z; the CThing type mask (0, `xor al,al`); Ego_r.pdb ??$GetPFirstThing@VCThingFilter_HasScriptName@@VCThing@@@CThingSearchTools@@QBE_N... (the only HasScriptName/CThing instantiation); callers CTCBoastUI::GlobalUpdate, CTCInventoryQuests::TakeQuest, CTCOracleMinigame::PlayGame.
// Callees: CThingSearchTools::PeekClassList() 0x0049C770, CThingFilter_HasScriptName::operator()(const CThing&) const 0x006A7E30.
// Shape (family M136, representative 0x0056D050): the landed CThingSearchTools GetPFirstThing loop (0x00512ED0 model) -- the
//   CThing type mask read through a local (`xor al,al ; jne`), IsIncludedInThingScans inline, the filter out of line; end()
//   re-read every pass.
// Header debt: engine/CThingSearchTools.h declares no member functions; the class is modelled locally to carry the member
//   template's real name; CThing as the landed retail-layout model.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00621f70/respell/0056d050 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ??$GetPFirstThing@VCThingFilter_HasScriptName@@VCThing@@@CThingSearchTools@@QBE_NABVCThingFilter_HasScriptName@@PAPAVCThing@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING_BODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasScriptName.h"
template bool CThingSearchTools::GetPFirstThing<CThingFilter_HasScriptName,CThing>(const CThingFilter_HasScriptName&,CThing**) const;
