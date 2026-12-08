# Agent BEH69 (2026-12-08): account B's name fixes + PRIORITY beh69 (worktree wt_BEH69)
Tools: BEH68's tools/ copied and repointed (agentBEH69 / wt_BEH69 / BEH69); fwcalls.sh repointed to /tmp/claude-0/egod_pdb_dl/debug tlc/FableWin.exe. Git shim on PATH
(tools/env.sh, nogit/). No git was run. Every grade / land_check waited on $S/LANDING_IN_PROGRESS (none seen). No header edited (HEADERS/ is empty).

## Running count
| state | n | rows |
|---|---:|---|
| landed-ready | 9 rows / 3 runs (SELF_SYMBOLS lines: uBN 6, uBB 2 (both rows had none), uCL 1) | uBN 006f09d0 00792240 0078e3f0 00793a00 007926c0 0078e5b0 (acctB_b12b ports + respells); uBB 00668b80 (port + respell) + 0094bca0 (binder port); uCL 00742290 (PRIORITY beh69 port + respell) |
| held | 0 | |
| not touched (UNMATCHED_ROWS) | 1 | 0x00F3C990 (RN69-2: label proposal only) |
| handed back as NAME_FIXES (not ported) | 4 | 0x0094CB40's CStlList binder (-> 0x00792240), 0x0080FAD0's ctor binder (-> 0x00668B60), 0x00743250 / 0x00743B10 (RN69-4) |
| not attempted (context) | | the two new headers (CGlobal_ToggleTimeDisplayScript.h / CExpression_PickpocketScript.h) + includer moves + the 0x00EED030 file rename; the 4 BEH68 scaffolding emitters; the ~21 local CModeHoverBase rows; the 8 nB1 Allocs; 0x00743DB0; 0x008E3720; PRIORITY beh66 .. beh60 |

## Landing order
1. uBN (land_scripted; 6 rows; no header; TABLE_CHANGES none; relabel.tsv 7 (6 rows + 0x00668B80's label only); T3 none; 5 tracker moves).
2. uBB (land_scripted; after uBN; 2 rows; no header; TABLE_CHANGES 2 deletes (the N_00668b60 lines, witness 0094bca0); no RENAME_MAP (a port: HEAD v new object MAP_EQUAL only with a third, debug-only dtor name mapped, logs/objmap_0094bca0.txt); relabel.tsv 1 (the same
   0x00668B80 line, idempotent); 1 tracker move). RN69-1 decides whether 0x00668B80's port is in.
3. uCL (land_scripted; 1 row; independent of 1 / 2; no header; no table line; relabel.tsv 1; no tracker move).

## T3_PORT_QUEUE lines answered
- none. uBB deletes one of the two made-up binders that nf303 `0x00668B60` (port (census)) lists; 0x0080FAD0's remains, so the line stays open.

## reloc_bindings lines deleted or respelt
- uBB deletes 2: `??0CIntelligentPointerConstThing@N_00668b60@@QAE@PAVCThing@@@Z` 00668b60 (witness 0094bca0) and
  `??4CIntelligentPointerConstThing@N_00668b60@@QAEAAU01@ABU01@@Z` 00668b80 (witness 0094bca0); the binder now names the pairs already bound by 0092fab0 / 0094f480.
- uBN, uCL: none. Self respells (SELF_SYMBOLS.tsv): uBN 6, uBB 1 (0x00668B80; uBB also adds 0x0094BCA0's unchanged Leaf as its first self line: neither row had one), uCL 1. No reloc_bindings line names any old self spelling.

## Findings
- The 0x0078E5B0 ICF question: no fold. Retail 0x0078FD60 calls both 0x0078E5B0 and 0x006EF410 once each; two byte-identical COMDATs from one object survived at
  two addresses, so the template ctor (0x0078E5B0; FableWin's FrameUpdate calls only it) and the copy ctor (0x006EF410) are two members. FableWin.pdb names both,
  Ego_r.pdb only the template ctor. More broadly retail keeps byte-identical COMDATs apart (~_List_base<T*> 0x004AB420 / 0x006F09D0 / 0x00792240) and keeps
  unreferenced ones (0x00743250 / 0x00743B10 have no xrefs): the link behaves as /OPT:NOREF,NOICF.
- 0x00742290 is not a fold either: all three callers are the CHoverAnim list (uCL README). It matched first try on fable_containers.h's default clear().
- 0x0094BCA0 included engine/CIntelligentPointer.h through engine/CThing.h before its own `#define FABLE_RETAIL_CINTELLIGENTPOINTER`, so the row compiled the
  non-retail branch. Moving the CIntelligentPointer macros above the first include kept RELOCATION_MATCH.
- The iterator rows (0x0078E3F0 / 0x00793A00) emit a pick-any `?_M_increment@?$_Rb_global@_N@std@@...` NEQ at 0x004292C0 (the /Os owner). It is not reachable
  and not the leaf, and its symeq is b22f7b6ac0d6, the same as the copies HEAD's landed 0x008010D0 / 0x00801200 objects already emit (the RN67-2 case).
- STANDIN_LEAF does not decode `??$?0` member-template ctors (RN69-3).
- Clang pre-check needs `-isystem $S/wine/vc71rtm/include` (precheck.sh / cc.sh have it; BRIEF_COMMON's line does not).
- Header set: none edited. Not touched: T1B1's (NScript* / CQ_* / CV_* / CScript* / CWorld / OpinionReactionRoot), DEF's, B's.
