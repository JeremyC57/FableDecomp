# r2_buildthemes (agent FIX6): 0x00B687D0 CEngineLandscapeRenderer::BuildThemes

HEAD DIFFER(327v1476) (strict LEAF_MISMATCH: the stub model emitted public `?BuildThemes@CEngineLandscapeRenderer@@QAEXXZ`) ->
**RELOCATION_MATCH, test PASS, non-strict and strict**, on the corrected 1483-byte retail extent. Written in plain C++: no `__asm`, intrinsic,
`volatile`, compiler flag or bare `__forceinline`.

Base: wt_BEH69 (main 4b3b60fd87). FIX5's escalated draft was finished here.

## What changed
- `rows/00b687d0.cpp`: re-authored over the shared headers in FableWin.pdb statement order (0x02C85100). Its leaf is the PDB spelling
  `?BuildThemes@CEngineLandscapeRenderer@@AAEXXZ` (private; Ego_r 0x009A9D30, FableWin 0x02C85100), already bound to 0x00B687D0 in the table.
  The row stops including `candidates/landscape_renderer_build_themes_compiled.h`; only the row and its test included it, so the header is
  orphaned after landing and left in place.
- `tests/00b687d0_test.cpp`: a new behaviour test compiled from the row itself. It has 3 cases and 17 checks; the PassPattern is unchanged.
- `HEADERS/engine/CEngineLandscapeRenderer.h` = **r1_layer_loadforeground's copy** plus one add-only, default-off opt-in,
  `FABLE_RETAIL_CLANDSCAPETHEME_CTOR`. FIX5 wrote that block; it is ported verbatim. It adds the FableWin.pdb `??0CLandscapeTheme@@QAE@XZ`
  (0x02C922D0, one PDB), which zeroes the six texture ids, then WaterHeight, then WaterType. Retail expands those 8 stores for resize(n)'s
  default element at 0x00B68814..0x00B68830. No layout change.
- `REBOUNDS.tsv` + `CATALOG_CHANGES.tsv`: the catalog extent 1476 cuts the tail. The body runs to its `ret` at 0x00B68D9A
  (`pop esi / pop ebp / pop ebx / add esp,4Ch / ret`), with int3 at 0x00B68D9B. The grade used a work oracle extended to 1483 from
  Fable.exe; the 1476 bytes are a prefix, checked. The coordinator runs the REBOUNDS command, as FIX2 r5 did for 0x00988A50.
- `TABLE_CHANGES.tsv`: one `add`, binding `??$GetDef@VCEngineThemeDef@@@CDefinitionManager@@QBE_NABVCCharString@@JPAV?$CDefPointer@$$CBVCEngineThemeDef@@@@@Z`
  to 0x00B6BD40, witness 0x00B687D0. This is the leaf of the landed RELOCATION_MATCH row 0x00B6BD40.
  - The call at 0x00B68899 targets 0x00B6BD40 (witness pair DISP32).
  - This TU now emits that COMDAT, and pk shows it EQ, 113 v 113.
  - The symbol is in no reloc_bindings line and no pending FIX5 / FAB1 TABLE_CHANGES; only the global-index overload is bound, to 0x0063F3A0.

## What made it match
FIX5's draft graded DIFFER(1509v1476). The whole residue was the CDefPointer handle:
- With GetDef<T> declared only, the address of the out handle escapes to an opaque call.
- VC7.1 then reloads and null-tests it at the release, and spills a texture index, so the frame is 0x50 against retail's 0x4c.
- `FABLE_RETAIL_CDEFINITIONMANAGER_PASS22_GETDEF_INDEX_BODY` is a landed opt-in, the one the callee row 0x00B6BD40 itself uses. It makes the
  body visible but `noinline`. c2 then keeps the def in ebp, rereads it in the last texture block, and drops the release's null test
  (`dec dword ptr [ebp+4] ; jne`, 0x00B68D58), exactly as retail does.
- This is the same effect GOTCHAS records for chunk Q19 and chunk 1012 (0x006B1A20). The CLandscapeTheme ctor and the for-scope idiom are as
  FIX5 / FableWin had them.
- One release variant was tried on the way, `FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE`. It narrowed the diff but did not match, and it is
  not used.

## Landing
- **Order: after r1_layer_loadforeground.** Both ship `engine/CEngineLandscapeRenderer.h`; this copy is r1's plus the ctor block, so it
  supersedes r1's. Landing it alone also works, because r1's GETMESHBUILDER block is inert without r1's row. Rebound 00b687d0 first, then
  the row, test, header and table add.
- RELOCATION_MATCH PASS ns + st holds on both table states:
  - the worktree table + this run's add (GRADE_new_alone_*);
  - worktree + FIX5 r1/r2 + FAB1 r1 adds + this add (GRADE_new_pending_*).
- 0x00B687D0 is in no T3_PORT_QUEUE line; the nf388 triage line has address "-".
- Naming: 0x00B687D0 and 0x00B6BD40 are already agree_pdb on both tables (nstat.py), so EXPECTED_MOVES is header-only. No NAME_FIXES and no
  descriptive names.

## Inferred (not proven)
- That the retail source used the `for` macro: FableWin shows only the debug prefix.
- That retail's TU saw the GetDef body. That is the mechanism the match points to; no source says so.
- Naming status comes from nstat.py on table copies, not from the tracker.

## Verified
- Grades, test, pk, pairs, purity and ppid are in evidence/GATES.txt.
- Cited retail addresses were checked against Fable.exe disassembly: 0x00B68814..30, 0x00B68899, 0x00B68D58 and 0x00B68D9A.
