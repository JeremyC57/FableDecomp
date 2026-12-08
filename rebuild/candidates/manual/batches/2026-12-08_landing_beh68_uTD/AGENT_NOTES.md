# Agent BEH68 (2026-12-08): BEH naming / re-port lane (PRIORITY beh68), worktree wt_BEH68
Tools: BEH67's tools/ copied and repointed (agentBEH68 / wt_BEH68 / --claim BEH68); vtsimN.sh now calls $A/tools/vtnortti.py. Git shim on PATH (tools/env.sh).
Every grade / compile / land_check waited on $S/LANDING_IN_PROGRESS (none seen). Breach to record: my very first orientation command ran `git log --oneline -1`
in the worktree (read-only) before I had read BRIEF_COMMON's no-git rule; no other git was run.

## Running count
| state | n | rows |
|---|---:|---|
| landed-ready | 16 rows / 4 runs | uTD 00eed030 (port + respell) + 00eed060 (pulled re-land); uMB 00739e20 (pick-any re-port); uHB 00743d40 (thin, RN67-1 scaffolding gone) + 00744040 + 00744160 + 008eac40 (ports onto the new header) + 008ec050 (thin ??_G respell) + 00744130 + 007441a0 (thin, regraded); uCT 00eecef0 + 00eeaec0 + 00ee94a0 (ctor pick-any) + 00eed090 + 00eeb760 + 00ee9f30 (thin ??_G) |
| held | 0 | |
| not attempted (context) | | 0x00742290 self / binder respell (needs a clear emitter on the real STLport list + the 0x00743250 CActiveFile port); the 8 nB1 script Allocs (0x00EE90A0 +7); 0x00743DB0 (new row); optional 0x008E3720; PRIORITY beh66 .. beh60 |

## Landing order
1. uTD (land_scripted; 2 rows; no header; TABLE_CHANGES none; DERIVED_TABLE_CHANGES_proposed 4 slot lines of ??_7CGlobal_ToggleTimeDisplayScript (witness 00eed060); relabel.tsv 1
   (00eed030 module `_unattributed` -> NScript::CGlobal_ToggleTimeDisplayScript) + the file rename in its README; T3 none).
2. uCT (land_scripted; 6 rows; after uTD; no header; no table line; T3 none).
3. uMB (land_scripted; 1 row; T3 nf303 0x00739E20 line set aside for pre / land and restored (T3_SETASIDE.tsv, RN68-1); no table line).
4. uHB (land_scripted; 7 rows; after uMB; HEADERS overlay: NEW engine/NCreatureMode_CModeHoverBase.h; relabel.tsv 1 (008ec050 `scalar deleting destructor'); no table line;
   RN68-2). Grade on a shadow root holding the three ported owners (thin rows include them).
uTD / uCT are independent of uMB / uHB.

## T3_PORT_QUEUE lines answered
- none. uMB's nf303 0x00739E20 line is set aside and restored unchanged, not answered.

## reloc_bindings lines deleted or respelt
- none in any run (all four TABLE_CHANGES.tsv are header-only). Self respells: 0x00EED030 (uTD) and 0x008EC050 (uHB) via SELF_SYMBOLS.tsv; neither old spelling is named by any
  reloc_bindings line.

## Findings
- Strict grading's SHARED_HEADER_AVAILABLE keys on engine/<Class>.h (plus engine/NPlayerGui_<Class>.h). A namespaced header engine/NCreatureMode_<Class>.h is not matched, so
  RN67-4's worry (the new header flags every row-local CModeHoverBase) does not arise; ~21 rows still model it locally (DEBT.tsv).
- With the implicit ~CModeHoverBase (R1), every TU that emits ??_GCModeHoverNormal / ??_GCModeWalkInAllDirections also emits ??1CModeHoverBase pick-any. It matches the retail
  111-byte copy only under 0x00743D40's macro set (FABLE_RETAIL_CMODEBASE_INLINE_DTOR, FABLE_RETAIL_DRAGONBASE_LIFETIME_PASS29, FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE):
  without INLINE_DTOR it calls ??1CModeBase (96 bytes); without DRAGONBASE the WeaponBasedFilter destructor stays a call. ??_G still calls it (not inlined).
- RN67-1: that natural emitter makes the scaffolding unnecessary: 0x00743D40 is a thin row of the 0x00744040 unit (FableWin compiland evidence), symeq-identical copy.
- 0x008EAC40 matched 99 / 99 on the real STLport vector / list (the list sentinel through malloc) at the first try; the vftable ??_7CModeHoverBase reads 16 / 16 OK.
- Script ctor rows: the uDC form fixes the ctor rows' LNK2005 only when their ??_G rows (which each carried a strong ctor copy) become thin rows too: census 6 -> 3 -> 0.
- Unresolved-set diffs need `unset LINK` (else LNK1181 bufferoverflowu.lib and an empty, vacuous diff). uCT / uHB used it; uTD's earlier set comparison did not: its
  LNK2001 counts (125 v 126) stand, its unique set is unverified (README restated).
- Header set: engine/NCreatureMode_CModeHoverBase.h (new, in uHB HEADERS). No other header edited; not DEF58's set.
- Claims: COORDINATION_CLAIMS.tsv line 1900 (PRIORITY beh68 lines, agent BEH68, claimed) covers all 16 rows; line 1901 claims engine/NCreatureMode_CModeHoverBase.h.
  BEH67's line 1832 is still "claimed" (RN68-3).
- reloc_bindings check: grep of rebuild/oracles/reloc_bindings.tsv for the old selves (?PersistTransfer_TimeDisplayActive_00eed030@CPersistable_00eed030@@,
  CModeHoverBase_scalar_deleting_destructor / CModeHoverBase_dtor of 0x008EC050's old row): 0 hits. No run deletes or respells a line.
- R522_7.tsv carries 0x00EED030 only. 0x008EC050's old row (a free __fastcall made-up self on a local one-pointer `struct CModeHoverBase { void* vftable; }`) may also qualify; not added, coordinator to decide at landing.
