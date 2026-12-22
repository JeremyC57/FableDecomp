# funclet_eh: the proof of an EH funclet row whose whole object changes

`funclet_eh.patch` changes `coordinator/kit/leafeq.py`, `coordinator/kit/land_check.sh` and `naming_batch/respell_batch.py` and adds
`coordinator/kit/leafeq_eh.py`, `coordinator/kit/leafeq_site.py`, `coordinator/kit/funclet_row.py`, `coordinator/kit/home_change.py` and
`naming_batch/test_leafeq_eh.py`. Paths are under `tools/decomp_pipeline/linux_lane/lane_tools/`. Made against FullDecomp 80511e79a5; it applies at 75199fa512 too. This is the whole patch; it replaces the
first one of 2026-12-22 (48 tests). Apply with `git apply` at the repo root.

## Reason

An EH funclet row (`// EH unwind funclet @ 0x...`) includes its parent's source and has no code of its own. When the parent becomes part of a unit
(Option S), the row's object gains the unit's other functions; when the parent's class model changes, other parts of the object change. The whole-object
comparison (step 7c) cannot be equal then. The plain leafeq is no way out: it reads the leaf's own section, and the funclet stands in the `.text$x`
tied to the parent. First cases: 0x012167D0 (parent 0x00C74360, B_REVERB_2) and 29 funclet rows of B_REVERB_3A.

| # | cause | change |
|---|---|---|
| 1 | the plain leafeq does not read `.text$x` and `.xdata$x` | `leafeq.py --eh --funclet HEX` (file `leafeq_eh.py`): the parent's section and COMDAT selection, and every section tied to it by its section definition record |
| 2 | nothing says which rows may use it | `funclet_row.py`, one rule for builder and gate (below) |
| 3 | the builder tries the plain leafeq for such a row, or none | `respell_batch.py` step 3: a funclet row whose whole object differs goes to `leafeq --eh` or back, never to the plain leafeq; on PASS it gets its LEAFEQ.tsv lines |
| 4 | the gate runs the plain leafeq for every LEAFEQ.tsv row | `land_check.sh` step 7d asks `funclet_row.py` first; a funclet row that does not fit the rule is a stop |
| 5 | a parent that turns pick-any on purpose differs in its selection | kit file `HOME_CHANGE.tsv` and `home_change.py` (below) |
| 6 | one old name stands for two retail functions, and a map has one new name for it | kit file `LEAFEQ_SITE.tsv` and `leafeq_site.py` (below) |

## What `--eh` compares

HEAD against new, under the rename map: the row's own LEAFEQ.tsv lines together with its parent's. Two new names for one old name are a FAIL, and a renamed
name that neither gives is a FAIL that names it. Compared are name, size, characteristics (so the alignment too), bytes and relocations of the parent's section and of every
tied section; the COMDAT selection; the symbols these sections define and the `.sxdata` entries that name one of them. A `$L` / `$T` label counts by its
place, not by its number; when it stands in a section outside the group, that section is compared too. `.debug$*` is left out, as in objeq_rename.
FAIL when an object has no `.text$x` tied to the parent or the number of tied sections differs. No accepts (R1c alignment, data addend) go with it.
It prints the row's funclet (label and offset), every map line used and the number of other functions in both objects. It says nothing about those:
the strong-definition, definer and owner-link steps stay as they are, and step 4 still needs the funclet row at RELOCATION_MATCH.

## Which rows (`funclet_row.py`)

All of these; any other funclet row stays in step 7c:
1. the source is only the include of the parent's source, at HEAD and new, and the parent is the one the row's comment names;
2. the parent is a row of the kit (rows.txt) with its own LEAFEQ.tsv line, or it stands in the kit's OPTION_S.tsv, in either column. A line there whose
   thin row is itself a funclet row does not count: every funclet row has such a line for its own parent, so with it the condition would always hold;
3. in the OPTION_S.tsv case the kit moves a function into that unit. A unit that was whole at HEAD keeps its funclet rows in step 7c, unless the parent
   has its own LEAFEQ.tsv line;
4. the head leaf in LEAFEQ.tsv is the parent's name: the parent's line of self_symbols.tsv, else its `// Leaf:`, and only last the funclet row's own line;
5. the comment gives the funclet's offset in the block.

The builder takes funclet rows last, so the LEAFEQ.tsv lines of their parents are there, and hands the same files to the same functions as the gate.

## HOME_CHANGE.tsv

Columns address, from, to, rule; one line per row whose own COMDAT selection changes on purpose, only NODUPLICATES to ANY. The file only states a
change; for now it may hold the five reverb rows and nothing else (EXTRA_RULES 2026-12-22), and `home_change.py` holds their addresses. Under `--eh` the
difference is accepted when the parent is in the kit's rows.txt and its line is exactly what the two objects show; everything else has to be equal.
Step 7d measures every line of the file in the gate's own objects and stops when one does not fit or when STRONGDEF.txt has a CLASH line for the row.
A kit author puts the file beside KIT.tsv; the builder copies it into the kit.

## LEAFEQ_SITE.tsv

A separate part: `leafeq_site.py`, one block each in `leafeq_eh.py`, `land_check.sh` and `respell_batch.py`, the test class `Site`. Read only under `--eh`.
First case: HEAD's `??1CMember_00ca7a20@@QAE@XZ` stands for two retail functions. 0x00CA7A20 calls 0x00CB1890 (~CBaseList), its funclet 0x01216C00 jumps to
0x00CA7A10 (~CGenericList<CBasePin>); B_DSHOW_2 names both correctly, and no map can. Columns address, section, offset, head_name, new_name; section is the
number in the `section N` lines of leafeq --eh, offset is hex:

    01216c00  1  7  ??1CMember_00ca7a20@@QAE@XZ  ??1?$CGenericList@VCBasePin@@@@QAE@XZ

A line is accepted only when all of this holds; a line that does not fit is a FAIL with its reason:
1. the relocation at exactly that place is REL32, with that old name in HEAD's object and that new name in the new one, in the `.text$x` tied to the parent
   and inside the row's own funclet (from its label to the next symbol), so never in another funclet of the parent;
2. the byte before the field is E8 or E9, the same in HEAD's object, the new object and Fable.exe; the field holds no addend;
3. the target decoded from Fable.exe, at the row's address plus the distance of the field from the funclet's label, is the one address the new name has in
   reloc_bindings.tsv after the kit;
4. the old name has one address in HEAD's reloc_bindings.tsv, another one than that target, or none;
5. the row's map gives another new name for the old name;
6. every byte of the section and every other relocation are equal, as without the file.
Each used line is printed with the retail target, and `LEAFEQ_SITE lines used: N of M`. At the end of step 7d `leafeq_site.py <kit> <log>` stops when a line
of the file was not used, or when no paragraph of the kit's README names the row and the two retail functions by address.
The builder reads the file beside KIT.tsv; its table "after the kit" is HEAD's with the names of the build added, and the gate reads the real one.

## Tests (`test_output.txt`)

- `test_leafeq_eh.py`, 80 tests on small COFF objects, no compiler. FAIL as asked: a byte in a funclet, another destructor, another unwind state or handler
  in `.xdata$x`, a missing funclet, two in changed order, `.text$x` tied to another function, a missing tied section, pick-any against strong both ways,
  the alignment, a plain function, a parent in neither column, a parent with only the funclet row's own line, a whole unit; a parent that is a row of the
  kit without a LEAFEQ.tsv line, a parent that is not in the kit; a name that neither the row nor its parent maps, two new names for one. For
  HOME_CHANGE.tsv: no line, a line for another row, the wrong direction, an unchanged selection, a parent that is no kit row, an address the file may
  not hold. For LEAFEQ_SITE.tsv, one test or more for each condition above, the unused line and the README.
- The other ten tests of `naming_batch/`: the same results with and without the patch, all OK.
- 0x01216C00 on the objects of B_DSHOW_2: FAIL without the LEAFEQ_SITE.tsv line, PASS with it.
- Rows whose parents have their own LEAFEQ.tsv line: B_DSHOW_2 0x01216E60 and 0x01217020 and B_SALREVERB_1 0x01216230 PASS as the kits stand. B_DSHOW_2
  0x01216AD0 and 0x01216AD8 FAIL and name the missing line, `??1CSectionLock_00ca6a30@@QAE@XZ` to `??1CAutoLock@@QAE@XZ`; with that line both PASS.
  0x01216100, on the objects of B_SALREVERB_1's rebuild (not finished), FAILs and names two missing lines, for `??0CAudioContextBase` and
  `??1CAudioContextBase`; with its parent 0x00C54090 as a kit row that has these two lines in LEAFEQ.tsv, written for the test, it PASSes.
- Real parents: the 32 landed funclet rows under rows of B_REVERB_3A, HEAD objects against the draft's. All 32 compare equal, three of them with their
  HOME_CHANGE.tsv line. By OPTION_S.tsv alone the rule lets 29 in; 0x012166E0, 0x012166EE and 0x01216710 need a LEAFEQ.tsv line of their parents.
- 60 landed funclet rows (every 23rd) against themselves, name and offset read from the row: 60 PASS.
- Plain leafeq, HEAD's tool against the patched one, on 318 LEAFEQ rows of 20 built kits, each as built, without the map, with a wrong leaf and HEAD against
  itself: the same output and exit code in all 1,272 runs.
- No kit was built and no gate was run with the patch.

## What it changes for other kits

- `funclet_leafeq_rows.tsv` lists the funclet rows in LEAFEQ.tsv of the kits under `pending/`: address, kit, parent, whether the kit has landed, how the parent
  stands in the kit. 339 rows in 32 kits (432 lines, some rows in several kits). 31 kits have landed (at least nine of ten staged sources read stand in
  the history of their file), with 309 of the rows; NE2_CLASS_3A never landed. These rows were proven with the plain leafeq: step 4 read the funclets, but
  nothing compared them with HEAD. In 431 of the 432 lines the parent has its own LEAFEQ.tsv line, so rule 2 lets the row in; the other one is 0x01211046
  of NE3_SOUND_PARAMS_1 (parent 0x00C0E8E0 without a line). `--eh` was not run over them.
- Kits already built with a funclet row in LEAFEQ.tsv: B_DSHOW_2 needs one map line for each of 0x01216AD0 and 0x01216AD8 and a LEAFEQ_SITE.tsv line for
  0x01216C00; B_SALREVERB_1 as handed over passes, and its rebuild needs the parent's two lines for 0x01216100.
- `funclet_self_lines.tsv`: 35 landed funclet rows whose self_symbols.tsv line is not the parent's name; some name another function of the parent's
  file (0x01216500), some an older name of the parent. For later; nothing here depends on it.
- A HOME_CHANGE.tsv or LEAFEQ_SITE.tsv beside KIT.tsv goes into the kit; no other kit has one.

## Not changed

The `--decl`, `--hthin` and `--gthin` paths of the builder keep the plain leafeq; their rows are no funclet rows.

## Checked by B's main session

Applied on a clean copy of FullDecomp's tools at 8828bb1c32: 80 of 80 tests pass, `bash -n land_check.sh` is clean, home_change.py is unchanged against the first patch.
leafeq_site.py was read against the nine points agreed with A. On the first patch, every byte of the three compared sections of 0x012167D0 (138 + 21 + 36) was changed one at
a time and each of its 17 relocations was pointed at up to three other symbols: every change made `--eh` fail.
