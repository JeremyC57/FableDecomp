// Leaf: ?SetEventParamsCallback@CSoundEventManager@@UAEXPAVCEventParamsCallback@LHA@@@Z
// Name (naming follow-on g01, 2026-12-14; F-NFB20-2): 0x00C10C80 is slot 3 (+12) of the libpk engine vtable 0x012B2748, the LHA::CEngine slot
//   that Ego_r.pdb (LF_CLASS 0x62CC0) and FableWin.pdb both declare as `void SetEventParamsCallback(LHA::CEventParamsCallback*)` at vftable offset 12; the retail `ret N` agrees.
//   The class is the libpk descriptive owner (no PDB or RTTI). Only the row's own name changed: the local views below are the landed
//   ones, so every callee keeps its landed spelling, and the comments that follow describe them under the old stand-in name.
// Descriptive: class CSoundEventManager; the basis is in rebuild/oracles/descriptive_names.tsv.
// Member setter at this+0x7cc: one stack arg, `ret 4`. __fastcall this=ecx.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#include "libpk/CSoundEventManager.h"
void CSoundEventManager::SetEventParamsCallback(LHA::CEventParamsCallback* callback) { EventParamsCallback = callback; }
