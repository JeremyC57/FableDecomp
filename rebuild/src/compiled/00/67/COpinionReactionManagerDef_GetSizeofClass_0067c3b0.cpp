// COpinionReactionManagerDef::GetSizeofClass() -- the def's size: returns sizeof(COpinionReactionManagerDef) = 0x32C
// Leaf: ?GetSizeofClass@COpinionReactionManagerDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0067C3B0, 6 bytes (`mov eax,32Ch ; ret`), virtual thiscall.
// Flags: (none)
// Name (agent DEF14, 2026-12-06, PRIORITY def15; T3 nf324 port): Ego_r.pdb + FableWin.pdb ?GetSizeofClass@COpinionReactionManagerDef@@UAEKXZ;
//   retail ??_7COpinionReactionManagerDef@@6B@ 0x0125B7DC slot 20 (CDefClassBase slot 20 GetSizeofClass) = 0x0067C3B0. Was the made-up free
//   function ?COpinionReactionManagerDef_GetSizeofClass@@YIHXZ (`int __fastcall`, no class). The 0x00434110 / 0x006314B0 form.
// Layout: engine/COpinionReactionManagerDef.h (FABLE_RETAIL_OPINION_STRENGTH_PASS26 over CParentDefClassBase.h; its _DEF_OVERRIDES opt-in declares
//   GetSizeofClass; FrequencyTraitsHigh ends at 0x32C), the define set of the landed ctor 0x00679560 less its ctor-body opt-ins.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#define FABLE_RETAIL_COPINIONREACTIONMANAGERDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_BLURRED_ATTITUDES_PASS29
#include "engine/CBlurredAttitudesDef.h"
#include "engine/COpinionReactionManagerDef.h"
unsigned long COpinionReactionManagerDef::GetSizeofClass() { return sizeof(COpinionReactionManagerDef); }
