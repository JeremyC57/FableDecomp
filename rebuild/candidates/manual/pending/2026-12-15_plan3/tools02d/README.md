# tools02d: 6b reads each new self against the landed objects that define it; a vftable's RTTI class keeps its template arguments; respell_batch builds header kits

Three patches against origin 66b91743d2 (`git apply --check` is clean for each and for all three together). Nothing changes until the
coordinator applies them. The coordinator ordered the widened 6b (S2_CST-2) ahead of the header mode (S2_HDRA-5). The naming_status
refinement comes from K03-2.

| file | what |
|---|---|
| `patches/01_strongdef_new_selves.patch` | `coordinator/kit/strongdef_check.py` (the new-self pass) and `kit/land_check.sh` step 6b (comment, census path, stop text) |
| `patches/02_naming_status_vft_typedesc.patch` | `naming_status.py`: a `??_7` reads against its full RTTI type descriptor |
| `patches/03_respell_batch_headers_prediction.patch` | `naming_batch/respell_batch.py`: `build --headers`, the K07-7 prediction fix, the HEAD grade on SELF_SYMBOLS lines |
| `test_tools02d.sh WT [OUT]` | replays one or more real cases per patch, with and without it, and prints `TEST_TOOLS02D_OK` (`PARTS=A` / `B` / `C` runs some parts only) |
| `logs/` | `test_tools02d.log`; `land_check_K07_patched.log` (the full patched gate on K07 at its landing parent) |

## 1. Step 6b reads each new self against its binders (S2_CST-2; patch 01)
**The gap.** Up to now, 6b compared the symbols a row object defines with the selves of *other* landed rows. A kit that respells a self
onto the name its callers already bind was never compared with those callers. If a caller defines that name (a same-TU stand-in body, or
an inline copy), the respell is an LNK2005 that no kit step links. K07's 0x0055FB80 was the case: 0x00560D00 defines the new
UpdateTransaction spelling strongly.

**The new pass**, in the same script, the same step and the same `STRONGDEF.txt`:
- **New selves.** A new self is a kit `SELF_SYMBOLS.tsv` line whose (address, symbol) HEAD's `self_symbols.tsv` lacks. The file has no
  header line.
- **Candidates for each new self:**
  - the census callers of the address (`$CENSUS_CACHE`, default `$S/census/cache`; the pass stops if the cache is missing, unless
    `STRONGDEF_NO_CENSUS=1`);
  - the rows `reloc_bindings.tsv` lists at that address;
  - every catalog row the census has not read;
  - the kit's own objects.
- **Compile filter.** A landed candidate is compiled (catalog flags, `OUT/sd/`) only when its translation unit names the function: its
  source, or a header it includes (closed over includers), names both the method and its innermost class. For a constructor, destructor,
  operator= or `??_G` / `??_E` / `??_7`, the class name is enough. A spelling the filter cannot read, such as `??2`, compiles every
  candidate. `STRONGDEF_NO_FILTER=1` turns the filter off for a control.
- **Verdicts**, when the home object and a candidate both define the new self:
  - one side strong (a plain section, or COMDAT selection 1): `CLASH`, and the run stops.
  - both pick-any: `comdat_cmp.py`. IDENTICAL is `SAME` and passes. DIFFERENT stops unless all three conditions hold:
    - the copy is unreferenced in its object (no relocation to it outside its own section and `.debug$` records);
    - a `pick-any debt (copy)` line books the candidate as an emitter of that home (the kit's `T3_ADD.tsv` or the landed
      `T3_PORT_QUEUE.tsv`);
    - the home comes first in catalog link order.

    When they hold it is `DEBT` and passes. This is the coordinator's caller-copy rule in EXTRA_RULES (66b91743d2): a referenced
    DIFFERENT copy is fixed now, so it stops even when booked.
  - `NOCOPY`: the home defines no copy of its new self. `NOCOMPILE`: a candidate with no catalog entry, or one that does not compile.
    Both are counted, so a 0 cannot read as "checked".
- **Retro mode.** `--selves FILE` (address and symbol lines) screens selves that have already landed. The home is compiled from the tree,
  and `--wide` adds every row whose unit names the function.

**Tests (`logs/test_tools02d.log`, part A, at ad2a263258):**

| case | applied 6b | patched 6b |
|---|---|---|
| A1: K07's dropped home 0x0055FB80 (its bd0c23ea67 staged source) | passes (the gap) | `CLASH 0x0055FB80 new self (strong) v 0x00560D00 (strong)` |
| A2: planted new self `??1LHString@@QAE@XZ` of 0x00561450, with 0x005615C0's identical copy | - | `SAME` |
| A3: the same, with one byte of 0x005615C0's copy flipped | - | `CLASH ... DIFFERENT, no T3` |
| A4: A3 plus a T3 `pick-any debt (copy)` line, home first (the copy is unreferenced) | - | `DEBT`, passes |
| A4b: a referenced copy (the string literal both leaves use), flipped and booked | - | `CLASH ... DIFFERENT and referenced` |
| A5: roles swapped, so the emitter links first | - | `CLASH ... no T3 pick-any debt line with the home first` |
| A6: `--selves` on 0x0055FB80, home compiled from the tree | - | the A1 clash |

**Full gate.** The patched gate on K07 at its landing parent fe81a73744^ gives `KIT_K07_GATES_PASS`
(`logs/land_check_K07_patched.log`):
- 6b reads 4 new selves and 30 candidate objects (2 landed ones compiled) and finds 0 definers;
- the step takes 46 s;
- with the filter off (`STRONGDEF_NO_FILTER=1`) the definer set is the same.

**Limit.** The pass screens new selves only. Two non-home rows that both define a symbol that is no row's self are not covered. o09-5 is
such a case: 0x005EBFA0's pick-any GetAllThings against 0x008A8570's strong stand-in, a live LNK2005. Only a link of every landed object
covers that class.

## 2. A vftable reads against its full RTTI type descriptor (K03-2; patch 02)
**Old rule.** `vft_basis` compared a `??_7` spelling's class with `rtti-vtables.tsv`'s class name, which drops template arguments. So
`??_7CTBaseSingleton@@6B@` at 0x0129C75C read as agreeing with RTTI `CTBaseSingleton<CCodeSectionManager>`.

**New rule.** The patch reads column 6 of `rtti-vtables-full.tsv` (`.?AV?$CTBaseSingleton@VCCodeSectionManager@@@@`). A spelling whose
class is not among the address's descriptors becomes `rtti_other`, and an address whose other spellings agree stays `rtti`.

**Tracker moves at ad2a263258** (test part B checks exactly these 11, all on `??_7` addresses; unchanged at 66b91743d2):

| addresses | move |
|---|---|
| 0x0124C5CC, 0x01257164, 0x01257178, 0x0125718C, 0x012571A0 (TransferableVector instances) | agree_unverified -> rtti_conflict |
| 0x01289890 CAIStateGroup_WorkBase, 0x0129C75C CTBaseSingleton, 0x0129F3E4 CParticleUpdateParamCallback, 0x012A81B8 CEngineDynamic3DResource | agree_pdb -> rtti_conflict |
| 0x0129F644 CDynamicObjectHeap | agree_unverified -> agree_pdb |
| 0x0129F650 CDynamicObjectHeap | split_unknown -> split_fixable |

**The four agree_pdb demotions** need no PDB-against-RTTI ruling. Their old `pdb_spelling` was the argument-less RTTI name and no PDB
spelling. Every PDB name set agrees with RTTI on the template:
- Ego_r types `CTBaseSingleton<CCodeSectionManager>`;
- Ego_d `??_7?$CTBaseSingleton@VCCodeSectionManager@@@@6B@`;
- the same holds for `?$CAIStateGroup_WorkBase@VCAIStateGroupBase@@`, `?$CParticleUpdateParamCallback@KK@NParticleEngine@@` and
  `?$CEngineDynamic3DResource@VCIndexBuffer@@$02@@`.

So the landed argument-less spellings are wrong, and these are respell candidates for a later kit. No pending kit's EXPECTED_MOVES lists
any of the 11 addresses: t01 / t02 listed five of them, and both have landed. Kits gated after this patch lands see the shift in their
baseline only.

## 3. respell_batch builds header kits, keeps an unchanged self in the prediction, and keeps the HEAD grade (patch 03)
- **`build --headers` (S2_HDRA-5).** The worktree may change shared headers. Every landed row whose source or test includes a changed
  header, and that preprocesses differently (the gate's step 4b reading, `lane_merge/equiv_check.py` against `git archive HEAD
  rebuild/include`), joins the kit:
  - its HEAD object is compiled against HEAD's headers and its new object against the kit's;
  - it must prove like any owner (with no kit pair it proves with the `$L` map alone);
  - a failing includer stops the build, because a header cannot be reverted per row;
  - the headers go into FILES.tsv.

  Without `--headers`, a header change is refused, as before.
- **K07-7.** A target whose binder is respelt while its own self keeps the old spelling no longer counts that spelling as gone. The
  prediction was a false agree_pdb.
- **HEAD grade.** A self line now carries the row's HEAD grade (an objeq-equal respell cannot change it), and RELOCATION_MATCH only for an
  address with no grade. The tool wrote RELOCATION_MATCH for every self line, so landed kits downgraded MATCH rows. Today that happened
  to 2 rows whose gate shows MATCH: 0x00865B30 (S2_03) and 0x00A76490 (r12). Their `self_symbols.tsv` grade should go back to MATCH (a
  2-line table fix for the coordinator).

**Tests (part C):**
- **C1, the S2_HDRA replay at 6d78a298a4^.** The two headers and 18 tests are staged and the kit lines come from S2_HDRA's RENAME.tsv.
  - The applied tool refuses the change.
  - The patched tool finds 22 includers of 2 headers and proves 22 rows with 21 moves; the tracker check matches.
  - Its kit equals the landed S2_HDRA kit field by field: RENAME (old / new / address), TABLE_CHANGES (action / symbol / target /
    witness), SELF_SYMBOLS (all four columns, MATCH grades included), FILES (path / sha1 / kind / head sha1), EXPECTED_MOVES, and all 42
    staged files byte for byte. Only notes and FILES column 4 differ.
- **C2, K07's 0x00A24A80 line at ad2a263258 (`--auto`).**
  - The applied tool proves binder 0x00B393D0 and predicts a move the tracker does not make (1 mismatch).
  - The patched tool predicts none and matches.

## Landing
Apply the three patches (independent; any order). Run `test_tools02d.sh` on a scratch worktree after applying: a patch that is already
applied skips its "applied tool" control and is noted. Part B needs the unpatched tracker first, so run it before patch 02 is applied, or
read its result from `logs/`.
