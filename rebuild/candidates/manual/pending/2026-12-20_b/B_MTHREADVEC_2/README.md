# B_MTHREADVEC_2 (replaces B_MTHREADVEC_1: the four PDB-named selves lose their descriptive lines): the five out-of-line STLport members of vector<CSuspendableProcessMicrothread*> (empty, back, pop_back, push_back, _M_insert_overflow) move onto engine/CSuspendableProcessMicrothread.h with their caller's spellings, so each becomes the pick-any home of the copy its caller already emits

Account B link-first kit (B3, group 2: wrong binding, split_fixable). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_MTHREADVEC_2.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at ed973e9b1e. Gated at ad98352e96: `KIT_B_MTHREADVEC_2_GATES_PASS` (`logs/land_check.log`).

**Replaces B_MTHREADVEC_1.** Same edits; main's review found empty / back / pop_back / push_back in PDB name sets, so only
0x00A44B40 keeps a DESCRIPTIVE line and the four selves move to agree_pdb.

**Problem.** CSuspendableProcessMicrothread::RunSuspendableProcess 0x00A44880 (landed on engine/CSuspendableProcessMicrothread.h, an
unoptimised body) calls five out-of-line members of its ProcessStack, `std::vector<CSuspendableProcessMicrothread*>`, and emits each as a
pick-any COMDAT of its own. The four target rows on B_LIST were row-local models with other spellings (`vector<CASuspendableProcess*>`
for empty / pop_back, `C00a44a70::M`, `CRetailVector_dword::PushBack_dword_00a44c20`), so the caller resolved to its own copies (group 2
split_fixable, W_nonrow_copy_pickany) and the rows were dead. push_back's callee 0x00A44B40 (in band, not on B_LIST) was a local
`vector<CUnprovenElement_00a44b40*>` model.

**Rows (5).** All self respells onto the shared header; no row-local class model is left. Each row is an explicit instantiation of the
header member under the caller's four opt-ins (FABLE_RETAIL_PASS22_SCOREBOARD_ORIGINAL_OVERFLOW_SCOPE, FABLE_RETAIL_STLP_MICROTHREAD_MALLOC_PASS30,
FABLE_RETAIL_MICROTHREAD_PROCESS_STACK_PASS30, FABLE_RETAIL_CASUSPENDABLEPROCESS_ACTIVE_PASS27), so its COMDAT is pick-any (selection 2)
like the caller's; every pick-any COMDAT the row emits that the caller also emits was checked comdat_cmp IDENTICAL against the caller
compiled at the tip (counts below). No home helper, no compiler flag (default flags, as at HEAD).
- 0x00A44930 `?empty@?$vector@PAVCSuspendableProcessMicrothread@@...@QBE_NXZ`. MATCH. 1 / 1 shared IDENTICAL.
- 0x00A44A70 `?back@?$vector@PAVCSuspendableProcessMicrothread@@...@QAEAAPAVCSuspendableProcessMicrothread@@XZ`. MATCH. 2 / 2.
- 0x00A44A80 `?pop_back@?$vector@PAVCSuspendableProcessMicrothread@@...@QAEXXZ`. MATCH. 2 / 2.
- 0x00A44C20 `?push_back@?$vector@PAVCSuspendableProcessMicrothread@@...@QAEXABQAVCSuspendableProcessMicrothread@@@Z`. RELOCATION_MATCH. 17 / 17.
- 0x00A44B40 `?_M_insert_overflow@?$vector@PAVCSuspendableProcessMicrothread@@...@IAEXPAPAVCSuspendableProcessMicrothread@@ABQAV3@ABU__true_type@2@I_N@Z`.
  RELOCATION_MATCH. 14 / 14.

**Callee pair (HAND.tsv, LEAFEQ).** push_back's old local model called `?InsertGrow_00a44b40@CRetailVector_dword@@...`; the header body
calls `_M_insert_overflow` of the same vector, which 0x00A44B40's new self carries. respell_batch's TABLE_CHANGES.tsv deletes the
stand-in spelling (its only binder, 0x00A44C20, is respelt) and adds the real one at 0x00A44B40.

**Names.** grep -F of each full spelling in ghidra_out/egor_pdb_names.tsv / fablewin_pdb_names.tsv / egod_carved_names.tsv: empty,
back, pop_back (egor + fablewin) and push_back (fablewin) are PDB names (one set = proven, no descriptive line). _M_insert_overflow
0x00A44B40 is in no set: DESCRIPTIVE.tsv adds it with basis `one-source:caller-binding` (precedent B_STDTPL_1, B_DEQUEAUX_2): push_back
binds it and STLport 4.6 names the member; the element type is the declared type of CSuspendableProcessMicrothread::ProcessStack in the
shared header (and the PDB's push_back over it), not a guess.
ORACLE_EDITS.tsv respells the stand-in shaped catalog name of 0x00A44C20 (`_global::PushBack_dword_00a44c20`), else the row would move to
catalog_standin.

**Old spellings (A rule 2657).** None of the five old self spellings has a binder or another definer at HEAD (bind index from the census
cache; grep of rebuild/src), apart from the InsertGrow stand-in whose only binder is 0x00A44C20 itself.

**Headers.** None changed. Tests unchanged (self-contained behaviour models).

**Link items cleared (group 2 wrong binding).** 0x00A44930, 0x00A44A70, 0x00A44A80, 0x00A44C20 (split_fixable); plus 0x00A44B40
(split_unknown, in band, not on B_LIST).

**Home changes.** Each row becomes the pick-any home of its instance; the caller's copies stay (pick-any, comdat_cmp IDENTICAL). No copy
retired, no caller edited.

**Rows touched that are in band, not on B_LIST / out of band.** 0x00A44B40 (self respell, as above; in no pause file). Caller 0x00A44880
read, not edited. Nothing out of band.

**Moves.** EXPECTED_MOVES.tsv (5): the four split_fixable selves to agree_pdb; 0x00A44B40 split_unknown to agree_descriptive.

**Left.** 0 lines.

## Landing
- Queue subject: `land: vector<CSuspendableProcessMicrothread*>::empty / back / pop_back / push_back / _M_insert_overflow move onto engine/CSuspendableProcessMicrothread.h with their caller's spellings as pick-any homes, 5 rows, 5 tracker moves`
- Body: `Link-first group 2 (account B, B3): RunSuspendableProcess 0x00A44880 spelt the five STLport members of its process stack and resolved to its own pick-any copies while the rows were row-local stand-in models. The rows now explicitly instantiate the shared header members under the caller's opt-ins (MATCH / RELOCATION_MATCH), comdat_cmp IDENTICAL to every caller copy; four PDB names (Ego_r / FableWin) and one descriptive one-source:caller-binding name (_M_insert_overflow, in no PDB set), one catalog name respelt, the InsertGrow stand-in callee spelling replaced. Built at ed973e9b1e.`
