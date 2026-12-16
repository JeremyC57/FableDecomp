// C3DMeshLODInfo::CanAbortResourceLoad(long) const -- a load may be aborted only past priority 1: `cmp [esp+4],1 ; setg al ; ret 4`
// Leaf: ?CanAbortResourceLoad@C3DMeshLODInfo@@UBE_NJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A23C20, 15 bytes; vftable 0x0129CDA4 slot 6 (retail RTTI .?AVC3DMeshLODInfo@@).
// Naming (P4A_E3B, E3): the self moves onto the RTTI class: ?CanAbortResourceLoad@C3DMeshLODInfo@@UBE_NJ@Z (Ego_r + FableWin name sets;
//   the virtual of engine/C3DMeshLODInfo.h under FABLE_RETAIL_C3DMESHLODINFO + FABLE_RETAIL_CMESHDATABANK_STATS_LOADING_PASS33). Was the free
//   stdcall stand-in _C3DMeshLODInfo_CanAbortResourceLoad@4 (no `this`); a thiscall body that does not read ecx is the same bytes.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CBANKFILEASYNCDATA_SIZEOF
#define FABLE_RETAIL_C3DMESH2_BUILDMESH
#define FABLE_RETAIL_C3DMESHLODINFO
#define FABLE_RETAIL_CMESHDATABANK_STATS_LOADING_PASS33
#include "engine/C3DMeshLODInfo.h"
bool C3DMeshLODInfo::CanAbortResourceLoad(long priority) const { return priority > 1; }
