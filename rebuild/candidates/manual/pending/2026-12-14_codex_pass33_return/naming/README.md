# Codex pass 33 naming changes: groups staged and gated for the coordinator (nothing here is landed)

Each `g<NN>/` is one closed group of in-place respells of landed rows, built from Codex's respell units
(`../respell/<addr>/`, `../rows/<addr>/respell/<addr>/`). Staged files live in scratch under `$S/naming/g<NN>/stage/` at their
repo-relative paths (`FILES.tsv` has the SHA-1s). `tools/` is the kit that produced them (repo tools only; no package script was run).

## How a group is built (tools/)
1. `sweep.sh` graded every landed unit once (new text: strict headers + strict leaf; HEAD text: plain), compared the two objects
   (`c32x/work/objcmp.py`) and read every leaf relocation of both (`reloc_identity.check`, the grader's own symbol -> retail target map).
   **Codex's BINDINGS.tsv files are not trusted** (16 column layouts, some without targets): every rename in a group is the measured
   difference between the HEAD object and the new object.
2. `grp.py prep / derive / meta`, `census.py`: staged files, payloads, TABLE_CHANGES, SELF_SYMBOLS, RELABEL, LABELS, DESCRIPTIVE, CATALOG.
   - A table line is deleted only when the group's row was its witness and no other landed row binds that spelling. `census.py` compiles
     every landed row outside the group whose source names the target address and reads its relocations; where one still binds the old
     spelling the line is **rewitnessed** to it instead (`CENSUS.tsv`), so the table stays true and the tracker keeps showing the split.
3. `gates.sh`: a symlink shadow of the repo with the group applied (staged files, table, self_symbols, descriptive names);
   `naming_status --dump-rec` there against a fresh HEAD baseline (`EXPECTED_MOVES.tsv` = the status moves; `SPELLING_MOVES.tsv` = addresses
   whose status stays and spelling count changes); `apply_table --dry`; `pk_all --leaf --merge-anon --fold-eg` on the new object (in the
   shadow) and the HEAD object; `c32x/fx/gained.py`; `vtgate2` where the object emits a `??_7`.
4. `link.sh`: a real VC7.1 link (`c32x/work/lnk.py`) of the group's new objects with the HEAD objects of the landed definers of every
   renamed target, and the same link with the group's HEAD objects; gate = no LNK2005 / LNK1169 the HEAD link lacks.

## Source forms (coordinator, 2026-12-14)
- **minimal** (g01): the landed file with only the edits the rename needs (`EDITS.py`), landed test untouched.
- **hybrid** (g02 on, automated): the landed file's comments (the leading block and every full-line inline note; old leaf names updated
  from the row's measured renames; the old `// Leaf:` / `// Flags:` lines dropped), two lines saying the body was ported and that the
  landed comments describe the pre-port body where they mention local models or stand-ins, then the Codex unit's text. No local model is
  added: the body is Codex's shared-header port, and the strict-header gate checks it.
- **leaf-only**: the unit renames nothing in the object; the landed file keeps everything and only `// Leaf:` becomes the full symbol.
- Tests: the landed test wherever it links and passes against the new object; otherwise Codex's test under the landed test's leading
  comments (`FORMS.tsv` per group).
- Header policy: strict headers, or HEAD's own verdict where HEAD's text is refused too (`HDR_AS_HEAD.txt`); a row whose verdict is worse
  than HEAD's is dropped. `// Leaf:` is always the full decorated symbol (retail's hash for anonymous-namespace names).

## Selection (`NOT_APPLIED.tsv`, `NAME_REVIEW.md`)
- Every landed respell unit was swept (new text v HEAD text, objects compared). A unit is eligible only when its object equals HEAD's
  apart from names. Phase 1 = units cited by a selection table or note of the return; phase 2 = the uncited ones (coordinator: include
  them, same gates). Superseded / outside-selection units, the CSoundEvent rows, name-review holds and every row a gate drops are in
  `NOT_APPLIED.tsv` with the reason.
- Groups are the connected components of "row renames address" (so no renamed address is shared between groups), ordered by addresses
  reaching agree_pdb; `tools/rungroup.py` drops a row on: objcmp not SAME, grade or test failure, pk_all NEQ / gained reachable copy,
  a tracker regression (new split, worse status, more spellings), a new multi-target symbol, a vftable gate line HEAD lacks, a new
  LNK2005, a non-PDB name without a descriptive line (or its `// Descriptive:` mark), an anonymous-namespace name without retail's hash.

## Rules applied
- A row is in a group only when: new grade MATCH / RELOCATION_MATCH under strict headers + strict leaf, test PASS under the repo's test
  contract, and objcmp says SAME (bytes, relocation offsets and kinds equal; only symbol names differ). Anything else is in
  `NOT_APPLIED.tsv` with the reason.
- No address may move from an agreeing status to a split, and no address may gain a spelling (`TRACKER_BAD.txt` empty). An address that
  is already split may stay split when landed binders outside Codex's units still use the old spelling (listed in `CENSUS.tsv`).
- A new name in no PDB set needs a `descriptive_names.tsv` line and a `// Descriptive:` mark; a PDB name is never replaced by a non-PDB one.
- The CSoundEvent window 0x00C20720..0x00C21D30 is skipped (another agent).
