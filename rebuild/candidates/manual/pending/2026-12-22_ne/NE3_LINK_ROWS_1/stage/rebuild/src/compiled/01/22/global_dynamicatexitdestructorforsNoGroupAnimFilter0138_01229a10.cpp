// CTCCreatureModeManager::CModeBase::`dynamic atexit destructor for 'BaseFilter'' -- destroys the static filter at exit (its inlined destructor leaves the CAnimFilterBase vtable)
// Leaf: _$E2
// Retail: Fable.exe (TLC, VC7.1) @ 0x01229A10, 11 bytes, in the .text$yd group (compiler atexit destructors), no arguments; registered by 0x0121ED80.
// Identity: Ego_r.pdb and FableWin.pdb ?BaseFilter@CModeBase@CTCCreatureModeManager@@1VCAnimFilterNoGroup@@A, a protected static member; in FableWin.exe
//   CModeBase::GetAnimFilter returns its address, as retail 0x00739E50 returns 0x01382438, whose .data word is the CAnimFilterNoGroup vtable 0x0122FFDC.
//   Was the file static s_NoGroupAnimFilter_01382438 (NE3, 2026-12-22, LINK_ROWS_TO_REPAIR.tsv).
// Shape: the constructor is folded into static data; VC7.1 emits the registrant (_$E1) and this destructor (_$E2) for the definition.
#define FABLE_RETAIL_CMODEBASE_BASEFILTER
#define FABLE_RETAIL_CANIMFILTER
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#define FABLE_RETAIL_CANIMFILTERNOGROUP_DTOR_SIZE_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CAnimFilterNoGroup.h"
#include "engine/CTCCreatureModeManager.h"

CAnimFilterNoGroup CTCCreatureModeManager::CModeBase::BaseFilter;      // 0x01382438
