# Codex kit rules (PLAN5)

The coordinator lands your kits through the shared gate
`tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.sh` (read its header comment: steps 0 to 8). A kit lands only if
every step passes. This file says what to check before you return a kit, so the gate's verdict is not a surprise.

Every rule in section 1 comes from a reason your pass 33 naming units were not applied
(`rebuild/candidates/manual/pending/2026-12-14_codex_pass33_return/naming/NOT_APPLIED.tsv`, 449 units). The count in brackets is how
many units each reason stopped.

## 1. Rules

0. **Decide first, and check the decisions** (PLAN5 section 5.2). Every kit has a `DECISIONS.tsv`
   (`address new_symbol basis evidence lane`). `plan5/tools/decisions_check.py` must pass on it before you build. It applies rules 1,
   2 (binder coverage, with `--rows`), 4 and 7 without a compiler; up to 136 of the 449 refused units could have stopped there.
   Basis values: empty or `pdb` / `rtti` / `one-pdb:<set>` for a proven name, `std` or `compiler` for a std / compiler-generated
   name, else a descriptive basis (rule 4).
   `plan5/NOT_APPLIED_DISPOSITION.tsv` lists each refused unit and where its address is now: never send one again unchanged.
1. **No stand-in-to-stand-in renames** [75: STANDIN_TO_STANDIN].
   - Never replace one placeholder by another. Placeholders include `CVar_<addr>`, `sub_<addr>`, `FUN_`, `T`, `Host`, `Unproven*`,
     `VirtualNN_*`, `<Class>_<addr>`, and a member name that only restates the address.
   - A new name must be either a retail name (PDB / RTTI / FSE / string evidence) or a best-guess name in retail's style with a
     DESCRIPTIVE line.
   - This holds for every identifier you add, not only symbols: a kit must not add a placeholder identifier (`field_<n>`,
     `CObject_<addr>`, `UnprovenSlot*`, ...) that HEAD lacks in the files it stages. The gate will check it
     once the coordinator adds the step (the pattern is in `plan5/tools/source_placeholders.py`); check it yourself until then.
   - **No prefix or casing convention.** Do not add `m_`, `p`, `g_` or camelCase to names. Retail's PDB members are not Hungarian
     (of about 117,600 members of `C*` classes, 131 start with `m_`). A best-guess name copies its class's PDB-named siblings.
2. **No new split: respell a symbol everywhere at once** [39: TRACKER NEW_SPLIT].
   - When you change the spelling bound at an address, change it in **every landed row that binds that address** (self row and all
     binders: the `rows_touched` column, plus every row whose source names the old spelling) in the same kit.
   - Also change every `reloc_bindings.tsv` line for it (TABLE_CHANGES `replace` / `delete` / `add`).
   - The tracker dry run (check 2.4) must show no move into `split_fixable`, `split_unknown` or `split_pdb_multi`, and no move out of
     an `agree_*` status.
3. **No gained pick-any copy that differs** [about 50: PK gained copies not EQ and reachable].
   - A renamed class or inline function changes the COMDAT names in every object that includes it. `pk_all.py` compares every
     function the new object defines against `Fable.exe` at that function's retail address.
   - A copy that was EQ or absent at HEAD must not become NEQ under its new name.
   - If it does, the rename belongs with that copy's own home row, in the same kit or in a later one, never as an unexplained gain.
4. **Every best-guess name has a basis** [16: UNCITED_NEEDS_DESCRIPTIVE; 6: NAME_REVIEW].
   - Each non-PDB, non-RTTI name needs one `DESCRIPTIVE.tsv` line (`action address symbol basis note`, action `add`).
   - The basis must be concrete: `style:<sibling class / method that the PDBs name this way>`, `string:0x<addr> "<text>"`,
     `sdk:<header and declaration>`, `fse:<manifest entry>`, `egocore:<file>`, `one-source:<which>`.
   - The note reads "no PDB / RTTI name found; insufficient naming evidence".
   - A name found in exactly one PDB set is used as proven, with no DESCRIPTIVE line; say "one-PDB (<set>)" in the README.
5. **Bytes never change** [21: NOT_SAME objcmp DIFF / NO_OBJECT].
   - Every row the kit touches, and every includer of a header the kit edits, must compile with its own catalog flags (and compiler,
     `Compiler = 'rtm-vs2003'` / `'qfe4035'`) to an object that `objeq_rename.py` finds equal to HEAD's object under the kit's
     RENAME map.
   - If the row's own self is unchanged and only callees are renamed, use `kit/leafeq.py`.
   - A header-policy warning the HEAD text lacks (a new local model of a class that has a shared header, a member added to a model)
     stops the gate at step 1e.
6. **Vftables** [8: vtgate2 BAD lines HEAD lacks]: for every object that defines a `??_7` vftable COMDAT, `vtgate2.py` must read the
   same as HEAD or better. It must never add a BAD line.
7. **One address, one name; one name, one address.** A new self spelling must not already be bound at another address in
   `reloc_bindings.tsv` or `self_symbols.tsv`, or decided for another address in `plan5/decisions/`, and the kit must not bind one
   symbol at two targets (gate step 3c). Where a stand-in name is shared by several addresses today (PLAN5 section 0.4), each
   address gets its own name in the same kit; a name the PDBs really share is in `naming/status/SHARED_PDB.tsv`. If two addresses
   really are the same retail name, ask in STATUS.md, and do not land either.
8. **Landed rows only** [12: NOT_LANDED]. A naming kit changes landed rows in place. No new rows: if a target is not in the catalog
   (`rebuild/build_candidates.ps1`), list it in STATUS.md.
9. **Purity and layout.**
   - No `__asm`, `naked` or `_emit` in a row or test, and `volatile` only where retail used it (`docs/pipeline/ASM_RULES.md`).
   - Model `this` with the shared header (`#include "engine/<Class>.h"`), never a new local struct for a class that has one.
   - Never rename a source file (PLAN4 ruling NAME-R1); keep `// Leaf:` lines complete and equal to the self symbol.
10. **One unit or one module per kit, 20 to 60 records** (20 to 40 where shared rows are involved). The coordinator may raise the
    size for reserved rows in FEEDBACK.tsv.
    - A unit (`plan5/OWNER_UNITS.tsv`) of 20 or more records is its own kit (split at 60).
    - **A module kit is the normal form for small units:** several units of fewer than 20 records from one module go into one kit:
      one libpk source file's address band, one GameCODA object, strmbase, or one game class's translation unit. A unit is still
      never spread over two kits that are pending at the same time, and only one kit at a time edits a given shared header.
    - A kit expected to move fewer than five tracker records is not built alone: merge it into a module kit.
    - Parents first: a class whose destructor or base carries debt copies lands before its members.
    - One build round per row or unit: if a row does not prove, leave it out with a LEFT.tsv line and a reason, and move on.
11. **Rows outside both lists.** A landed row is yours to stage, listed under "Unlisted rows" in the kit README, when all of these hold:
    - it is in neither `RESERVED.tsv` nor `SHARED_ROWS.tsv`;
    - it binds a spelling of an address assigned to you;
    - no other lane's `rows_touched` lists it;
    - no pending kit's FILES.tsv or OWNERS.tsv lists it.

    The gate's residual-binder census (step 3b) is the check. Do not send a reservation request.
12. **Tests are rows.** When a spelling changes, grep `rebuild/tests` as well as `rebuild/src` for the old spelling and the old class
    token. A test that still *defines* the old callee (a local model) is staged in the same kit. This is gate step 3b, which held
    `CX_D8_InstanceMailboxes_1`.
13. **Evidence depth.**
    - A proven name: the source and where it was read, one line. A `codex/MAP_LEADS/` line's `evidence` field is enough.
    - A best-guess name: the DESCRIPTIVE basis.

    Nothing more is required, and nothing more is read by `decisions_check.py` or the gate. A class may be named before all its
    members are identified; the unidentified members take best-guess names in the same kit.
14. **No kit, no package.** A package holds only:
    - kit folders, each with `logs/gate.log` ending in `KIT_<KIT>_GATES_PASS` (or the steps 0 to 5 log, if your setup cannot run
      6b; say so);
    - `CXD_` decision folders;
    - STATUS.md and SHA256SUMS.

## 2. Checks to run before returning a kit (write each result into the README)

0. **The whole gate first.** Run `bash <kit>/land_check.sh <out>` in a clean scratch copy of the tip, with the kit placed at its
   pending path. Checks 1 to 6 are what it runs; use them one by one only to find out why it stopped.

Run these in a scratch copy of your checkout, with the kit applied there, against your VC7.1 RTM toolchain and the retail exe. The tool
paths are repo-relative. `verify_and_land.py` runs natively on Windows (`FABLE_VC71`, default `D:\Tools\vc71`; `FABLE_VC71_VS2003` for
`rtm-vs2003` rows).

1. **Grade.** Build a recheck payload with `python3 tools/decomp_pipeline/linux_lane/lane_tools/recheck.py <out> --with-includers
   <addr|src>...` for every touched row. Then run
   `python3 tools/decomp_pipeline/linux_lane/lane_tools/vland.py <out>/payload.json <out>/oracle.tsv --recheck-landed` with
   `LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_STRICT_HEADERS=1`. Every row must be MATCH or RELOCATION_MATCH with its test PASS.
2. **Rename equality.** For each touched row, `python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/objeq_rename.py
   <head.obj> <new.obj> <kit>/RENAME.tsv` must print PASS. For an unchanged self with renamed callees, `kit/leafeq.py` (see
   `tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py` for how it is called) must PASS; list those in LEAFEQ.tsv.
3. **Pick-any.** `python3 tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py <new.obj> <addr> --leaf=<self> --tsv` and the
   same on HEAD's object. Under the rename map, no NEQ line in the new output that HEAD's lacks.
4. **Tracker.**
   - In a scratch copy, run `python3 tools/decomp_pipeline/naming_status.py --out <d0> --dump-rec <before.json>`.
   - Apply the kit there: `tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/apply_table.py <kit>/TABLE_CHANGES.tsv`, the SELF_SYMBOLS lines into
     `rebuild/oracles/self_symbols.tsv`, the DESCRIPTIVE lines into `rebuild/oracles/descriptive_names.tsv`, and the staged sources.
   - Run naming_status again into `<after.json>`, then
     `python3 tools/decomp_pipeline/linux_lane/lane_tools/plan4_lane/census/mv.py <before.json> <after.json> <kit>/EXPECTED_MOVES.tsv`.
   - EXPECTED_MOVES must be exactly the tracker's output, never typed by hand. It must contain no move into a split status and no move
     out of an agree status.
   - `python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/bindings_multi_check.py rebuild/oracles/reloc_bindings.tsv` must
     report no new multi-target symbol.
5. **Vftables.** `python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/vtgate2.py <obj>` for each object that defines a
   `??_7`, on HEAD and new; the verdict must not get worse. Put a VT_ACCEPT line only for a strict improvement.
6. **Headers.** For each edited header,
   `python3 tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/equiv_check.py <head include tree> <new include tree> <out.tsv>`
   lists the includers whose preprocessed text changed. Every one of them is a kit owner (OWNERS.tsv) and passes checks 1 and 2.

## 3. Kit format

- **Start each kit as a copy of a landed kit's file set:** `rebuild/candidates/manual/pending/2026-12-15_plan3/P4A_R11B1/`. Keep every
  file, and keep the header line of the tables a kit does not use. Include `land_check.sh` (the two-line stub) unchanged.
- **`FILES.tsv`:** one line per staged file:
  - `staged_path` (repo-relative);
  - `sha1` (of the staged file);
  - `lines`;
  - `scratch_location` (`stage/<staged_path>`);
  - `kind` (`replace`, or `add` for a new header);
  - `head_sha1` (the file's sha1 at your Base commit).
- **`stage/`** holds the full new text of every staged file at its repo path.
- **`ROWS.txt` / `rows.txt` / `OWNERS.tsv`:** the kit's rows and every owner (a row whose text the kit changes, or that includes a
  changed header and must re-prove).
- **`DECISIONS.tsv`** (`address new_symbol basis evidence lane`): every name the kit gives, written before the edits (rule 0). A
  decisions-only return (START_HERE section 5) has this file, README.md and LEFT.tsv, and no `stage/`.
- **`SELF_SYMBOLS.tsv`** (`address symbol status leaf_given`), **`TABLE_CHANGES.tsv`** (`action symbol target witness note`),
  **`DESCRIPTIVE.tsv`**, **`LABELS.tsv`** (`address name evidence`, the catalog / Ghidra label for a renamed function), **`RENAME.tsv`**
  (`old new`), **`LEAFEQ.tsv`**, **`EXPECTED_MOVES.tsv`**, **`T3_ADD.tsv`** (a T3_PORT_QUEUE line for anything you leave that needs a
  port), **`LEFT.tsv`**.
- **`README.md`** contains:
  - `Base: <commit>`;
  - the evidence per name (the source and what it says);
  - each check of section 2 and its result;
  - tracker moves per status;
  - header claims;
  - a landing block with `Queue subject:` `` `land: <human sentence> (Codex kit <KIT>)` `` and `Body:` one paragraph.
- No file over 400 KB. No objects, logs over 400 KB, retail bytes or PDB data in a kit.
