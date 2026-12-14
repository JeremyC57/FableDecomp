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

## Merge rule (coordinator, 2026-12-14)
Staged sources are the **landed file with only the edits the rename needs** (the `// Leaf:` line, respelt declarations and calls, comments
that named an old spelling); every other landed comment and line stays. Tests are the landed tests, untouched unless a row's README says
otherwise. Codex's unit is the reference for the new spellings and for the object the merge must reproduce; its text is not copied.
Each group's `EDITS.py` is the exact edit list (`tools/medit.py` helpers: every `sub` asserts its match count).
- `// Leaf:` becomes the full decorated symbol on every staged row (the strict-leaf gate needs it; landed rows often carry a bare name).
- **Header policy:** a landed row that still declares local classes is refused by `LANDVERIFY_STRICT_HEADERS=1` at HEAD already. Such a row
  is graded strict leaf + plain headers, the same header verdict HEAD's own text gets (`HDR_AS_HEAD.txt`); moving it onto the shared headers
  is what Codex's full rewrite did and is exactly the change the merge rule declines. Rows HEAD passes strict are graded strict.

## Rules applied
- A row is in a group only when: new grade MATCH / RELOCATION_MATCH under strict headers + strict leaf, test PASS under the repo's test
  contract, and objcmp says SAME (bytes, relocation offsets and kinds equal; only symbol names differ). Anything else is in
  `NOT_APPLIED.tsv` with the reason.
- No address may move from an agreeing status to a split, and no address may gain a spelling (`TRACKER_BAD.txt` empty). An address that
  is already split may stay split when landed binders outside Codex's units still use the old spelling (listed in `CENSUS.tsv`).
- A new name in no PDB set needs a `descriptive_names.tsv` line and a `// Descriptive:` mark; a PDB name is never replaced by a non-PDB one.
- The CSoundEvent window 0x00C20720..0x00C21D30 is skipped (another agent).
