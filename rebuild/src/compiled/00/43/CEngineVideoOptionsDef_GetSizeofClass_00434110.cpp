// CEngineVideoOptionsDef::GetSizeofClass() -- the def's size: returns sizeof(CEngineVideoOptionsDef) = 0x78
// Leaf: ?GetSizeofClass@CEngineVideoOptionsDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00434110, 6 bytes (`mov eax,78h ; ret`), virtual thiscall.
// Name (agent DEF13, 2026-12-06, PRIORITY def13): FableWin.pdb ?GetSizeofClass@CEngineVideoOptionsDef@@UAEKXZ (one PDB set: proven); retail
//   ??_7CEngineVideoOptionsDef@@6B@ slot 20 (CDefClassBase slot 20 GetSizeofClass) = 0x00434110, the slot reader of the def11_pdcbE landing.
//   Was the made-up ?Get@T@@QAEHXZ over a one-line stand-in struct T. The 0x00677350 (CThingBaseDef) form.
// Layout: engine/CEngineVideoOptionsDef.h (FABLE_RETAIL_CENGINEVIDEOOPTIONSDEF_PASS22_FIELDS over CParentDefClassBase.h, its
//   _PARENT_OVERRIDES declaring GetSizeofClass; sizeof 0x78 asserted), the define set of the landed Alloc 0x00434540.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CENGINEVIDEOOPTIONSDEF_PASS22_FIELDS
#define FABLE_RETAIL_CENGINEVIDEOOPTIONSDEF_PARENT_OVERRIDES
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#define FABLE_PDCB_TYPED_MEMBERS
#include "engine/CEngineVideoOptionsDef.h"
unsigned long CEngineVideoOptionsDef::GetSizeofClass() { return sizeof(CEngineVideoOptionsDef); }
