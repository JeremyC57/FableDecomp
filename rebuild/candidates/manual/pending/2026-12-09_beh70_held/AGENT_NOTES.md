# Agent BEH70 (2026-12-08): PRIORITY beh70 (worktree wt_T1B2 at 9816d92e4f)
Tools: agent_kits/beh66 copied to tools/ and repointed (S / agentBEH70 / wt_T1B2 / BEH70); git shim nogit/git answers from the worktree. No git was run.
land_check_noclaim.py reads LC_ROOT (= the worktree) instead of /home/user/FableDecomp, and lcnc.sh keeps the shim on PATH. New: g2.sh (head / new x
strict / non-strict recheck grades), gates2.sh (pk new + HEAD diff, vtgate2, trksim2, land_check pre), objeq.py (object equality without debug
sections), ppid.sh (NFB13 form, parallel), listpairs.py / secorder.py (RN69-4 search). Every grade waited on $S/LANDING_IN_PROGRESS (one wait, ~23:10).

## Running count
| state | n | rows |
|---|---:|---|
| landed-ready | 6 rows / 2 runs | hair: 00893c00 + 00e50150 00e50210 00e502e0 (no byte change); list: 0094cb40 0080fad0 (binder ports) |
| landed-ready | 16 rows / run scripts | 9 CGlobal_ToggleTimeDisplayScript + 7 CExpression_PickpocketScript rows onto the two headers (no byte change) + the 0x00EED030 file rename (CATALOG_CHANGES) |
| landed-ready | 6 rows / run scaff | 0x00EECEF0 / 0x00EEAEC0 / 0x00EE94A0 scaffolding -> thin rows of their Alloc TUs; 0x00EED090 / 0x00EEB760 / 0x00EE9F30 re-pointed (4 of the 6 overlap scripts: land after it) |
| not done (DEBT.tsv) | 0x00739E20 + 21 + 8 | 0x00739E20 (why not: scaff README); the ~21 CModeHoverBase rows; the 8 nB1 Alloc families; 0x00743DB0 / 0x008E3720 / beh66..60 not reached |
| held | 2 | 00743250 / 00743b10 (RN69-4: no second source; HELD.tsv) |
| handed back as NAME_FIXES | 4 rows | 0x00668B60's made-up binder in 0x0078E820 / 0x00793D20 / 0x0096C2E0 / 0x0091EB60 |

## Landing order
1. hair (land_scripted; 4 rows; HEADERS/engine/fable_nscript_forward.h, new add-only opt-in FABLE_RETAIL_ECLOTHINGCOVERSAREA_ENUM; no table line;
   SELF_SYMBOLS 4 (3 unchanged + 0x00893C00's first); no tracker move; T3 none).
2. list (land_scripted; 2 rows; independent of hair; no header; TABLE_CHANGES 1 delete; HAND_TABLE_CHANGES 1 rewitness; 1 tracker move; T3 none).
3. scripts (land_scripted; 16 rows; HEADERS: NEW engine/CGlobal_ToggleTimeDisplayScript.h, engine/CExpression_PickpocketScript.h add-only opt-in;
   CATALOG_CHANGES: 0x00EED030 Source / TestSource rename, do the file rename (git mv) first; SELF_SYMBOLS 16 (9 first lines); no table line, no move).
4. scaff (land_scripted; 6 rows; AFTER scripts: 0x00EECEF0 / 0x00EEAEC0 orig = scripts' rows, so its pre is stale until scripts lands; no header,
   no table line, no move).

## T3_PORT_QUEUE lines answered
- none (nf303 0x00668B60 stays open: four rows still bind its made-up ctor spelling).

## reloc_bindings lines deleted or respelt
- list deletes `??1?$CStlList@PAVCThing@@@@QAE@XZ 00792240` (witness 0094cb40) and rewitnesses `??0CIntelligentPointerConstThing@@QAE@PBVCThing@@@Z 00668b60`
  0080fad0 -> 0078e820 (HAND_TABLE_CHANGES). hair: none.

## Header opt-ins (macros)
- engine/fable_nscript_forward.h: FABLE_RETAIL_ECLOTHINGCOVERSAREA_ENUM (run hair; both the MSVC and the g++ branch).
- engine/CExpression_PickpocketScript.h: FABLE_RETAIL_CEXPRESSION_PICKPOCKETSCRIPT_NOMASTERBASE (run scripts; its one assert pinned _AT(28)).
- engine/CGlobal_ToggleTimeDisplayScript.h: NEW (run scripts), no macro of its own (needs FABLE_RETAIL_NSCRIPT).

## Findings
- All three PDBs carry the full EClothingCoversArea (11 enumerators, COVERS_BODY_AREA_*); Ego_r / FableWin need the 4 KB repack for llvm-pdbutil.
- The made-up 0x00668B60 ctor spelling is shared by five landed rows at global scope (one table line, witness 0x0080FAD0): a binder port of one row
  must rewitness, not delete.
- RN69-4: object section order does not predict retail address order across objects (0x00744040's object), so BEH69's one source is weaker than
  stated; retail has 67 groups of identical 25-byte STLport list destructors, nearly all unreferenced pairs.
- A ppid run over a symlink include tree shows __FILE__ path differences in rows that expand fable_string.h asserts: normalise before calling it a move.
- Both script classes derive from CLevelScriptNoMasterBase in Ego_r and FableWin (LF_BCLASS), so the PDB form is the NOMASTERBASE one.
- A script Alloc TU emits its class's in-class ctor and ??_G as pick-any COMDATs EQ at the retail addresses even though Alloc inlines the ctor:
  the BEH68 scaffolding emitters for those classes are replaceable by Option S thin rows (run scaff); projected (not checked) to hold for the nB1 families once moved.
- No row of retail's CModeBase unit (0x00739E40 .. 0x00739EE0) defines or references ??1CModeBase: 0x00739E20 keeps its scaffolding.
- The other 00/ee script families (WatchForHeroDeath, Follow, Wait, Dig, Picklock, Steal, GiveHeroItemsFromRewardChest, OpenChest) model the class on CScriptBase; seen in WatchForHeroDeath (and the Steal Alloc): a strong ctor in both the ctor row and the Alloc row (an LNK2005 pair); the other six not checked; DEBT.tsv has the per-class plan.
