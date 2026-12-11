# C32V run r2: nine new rows from Codex pass 32 bucket A (236 to 529 B)

Rows (smallest first): 0x00C69A70 CFloatReverbDspEngine::CreateReverbBuffers (236 B, MATCH), 0x00A77780 CNavRegion::IsConnectedToRegion (298),
0x00939670 CAIStateGroup_SitRoundCampfire::IsRunnable (358), 0x00C6E050 CSalRenderPan::SetPosition (369), 0x008818A0
NScreenEffect::CScreenEffectPriorityStack::DeleteScreenFilterEntry (410), 0x0088AC90 GFSaveSkeletalMorphTargetToFile (417), 0x00A44420
GFIsPointInTriangle (424), 0x0062D190 CWorld::EAUseProjectileWeaponThirdPerson (492, T1B new start), 0x006E3890 CTCTalk::PlaySpeech (529).
All are new rows (no build_candidates.ps1 entry): route R56-2 (`session_kit/batch_template.sh`): rows.tsv, payload.json, SELF_SYMBOLS.tsv,
TABLE_CHANGES.tsv. Every extent ends in padding (PAD).

## What changed against Codex's return
- Sources: Codex's selected source (ROW_INDEX.tsv), unchanged.
- Tests: Codex's, unchanged, except 0x0062D190: its 13 `#pragma comment(linker, "/alternatename:...")` lines are removed. All sat inside the
  `#ifdef FABLE_TEST_LINK_SUBJECT` branch that the repo contract never enables (tools/strip_alt.py). Proof (evidence/TEST_STRIP_IDENTITY.txt):
  Codex's test and the stripped one compile to the same disassembly, the same .data / .rdata / .drectve and the same symbol table
  (apart from the build path in the .file record and the .debug$S length).
- payload.json module / name come from the demangled `// Leaf:` (llvm-undname), not the stand-in manifest names. MANIFEST_RELABEL.tsv lists
  the six manifest lines whose name or module changes (incl. 0x0062D190 `sub_0062d190` / `_t1b` in the worktree's functions.tsv).

## Set-specific lines
- **BOUNDS.tsv (T1B)**: 0x0062D190, 492 B, `?EAUseProjectileWeaponThirdPerson@CWorld@@QAEXPBVCGameEvent@@@Z`. Evidence: function_partition
  REFERENCED_QUEUE.tsv (code_ptr reference, MISSING from the catalog, Ego_r + FableWin name), and the row's 492 B end in retail int3 padding
  (verify/extent_check.tsv: 492 of 496, PAD).
- **DESCRIPTIVE_NAMES.tsv**: 0x00C6E050 `?SetPosition@CSalRenderPan@@UAEXMMMMPBM_N1@Z`, basis one-source:gamecoda-sdk. No PDB set names it.
  Checked here: the SDK's CODAApi.lib defines the symbol (llvm-nm T). Codex: release and debug SalRenderPan.obj name the vftable slot and the
  369-byte body. The sibling CSalRenderPanDelay::SetPosition (0x00C6D150) has the same basis at HEAD. 0x00C69A70 already has its line at HEAD.
- **TABLE_CHANGES.tsv**: 8 adds, one per relocation pair with no binding at HEAD (witness = the row). The anonymous-namespace ctor
  `??0CCreatureAction_HeroRangedWeaponUseDummy@?A0x...` (0x0062E9B0, called by 0x0062D190) is written with the exe RTTI's hash `?A0x13af75c9`
  (GOTCHAS 501), not the build-path hash of the vland object.
- CATALOG_CHANGES.tsv: full flag strings for 0x00939670 (`/Os`) and 0x0088AC90 (`/Gr`).
- T3: no T3_PORT_QUEUE line names these rows (T3_PULL.tsv empty).

## Gates (evidence/GATES.txt, per row)
- Grade: MATCH (0x00C69A70) or RELOCATION_MATCH, on each row's own `// Flags:` (flag / pragma sweep off). Graded with strict headers and
  strict leaf, and again without the strict env. Test prints `<addr>_TEST PASS` (test /Od, MS link.exe with the row object only).
- How each test reaches the row: eight `#include` the row source (includes-row). **0x0062D190 is body-copy**: the test compiles the row's
  function text verbatim (tools/bodycopy.py: whitespace-normalised substring) over its own stand-in types, so it runs the row's logic but not
  the row's object. That falls under ruling R-HOSTMODEL with r1's two model tests. If the ruling says no, drop 0x0062D190 and its BOUNDS and
  TABLE lines from the run: no other row depends on it.
- Purity genuine (source and test). No `__asm` / `naked` / `_emit` / `/alternatename` / `#pragma comment(linker` in any row or test.
- pk_all (`--merge-anon --fold-eg`): 0 NEQ, 0 NEQ_AMBIG. Every EQ address is a landed definer.
- Link duplicates: definers = every landed row defining a symbol these objects define (self_symbols + Leaf lines) plus the landed rows at
  pk_all EQ addresses, 22 in all. Each was compiled from HEAD (0x00405C10 and 0x007B82C0 here; the others in triage). deflink.py `/FORCE`
  finds no duplicate involving a row object (LINK_*.txt).
- vftables: only 0x00939670 emits one: vtgate2 GATE2 OK.
- objcheck9: the `U:` findings are the relocation pairs that TABLE_CHANGES.tsv adds (the globals 0x01375751, 0x013B86D9, 0x013B86DA and
  0x013D2D28, CScreenEffectPriorityStack's `_Rb_tree::erase`, the anonymous ctor). The two `leaf:` findings are the SDK names (0x00C69A70,
  0x00C6E050), which have descriptive lines.
- Names: seven in Ego_r + FableWin. Two GameCODA SDK one-source names with descriptive lines.
- Tracker dry run (naming_status --dump-rec in a shadow with the rows, their self symbols, the table adds and the new descriptive line):
  7 moves, all `- -> agree_pdb / agree_descriptive`; 0 new splits (EXPECTED_MOVES.tsv). The other five rows are already agree_* at HEAD.
- Ownership (evidence/OWNERSHIP.txt): no T3 line, lock or open claim names a row. The CODEX32 reservation covers them.
