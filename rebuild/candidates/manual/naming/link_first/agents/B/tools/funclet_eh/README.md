# funclet_eh: the proof of an EH funclet row whose parent function moves into a unit

`funclet_eh.patch` changes `coordinator/kit/leafeq.py`, `coordinator/kit/land_check.sh` and `naming_batch/respell_batch.py` and adds
`coordinator/kit/leafeq_eh.py`, `coordinator/kit/funclet_row.py`, `coordinator/kit/home_change.py` and `naming_batch/test_leafeq_eh.py`. Paths are under
`tools/decomp_pipeline/linux_lane/lane_tools/`. Made against FullDecomp 80511e79a5; it applies at 020ca53d02 too. Apply with `git apply` at the repo root.

## Reason

An EH funclet row (`// EH unwind funclet @ 0x...`) includes its parent's source and has no code of its own. When the parent becomes part of a unit
(Option S), the row's object gains the unit's other functions, so the whole-object comparison (step 7c) cannot be equal. The plain leafeq is no way
out: it reads the leaf's own section, and the funclet stands in the `.text$x` tied to the parent. First cases: 0x012167D0 (parent 0x00C74360,
B_REVERB_2) and 29 funclet rows of B_REVERB_3A.

| # | cause | change |
|---|---|---|
| 1 | the plain leafeq does not read `.text$x` and `.xdata$x` | `leafeq.py --eh --funclet HEX` (file `leafeq_eh.py`): the parent's section and COMDAT selection, and every section tied to it by its section definition record |
| 2 | nothing says which rows may use it | `funclet_row.py`, one rule for builder and gate (below) |
| 3 | the builder tries the plain leafeq for such a row, or none | `respell_batch.py` step 3: a funclet row whose whole object differs goes to `leafeq --eh` or back, never to the plain leafeq; on PASS it gets its LEAFEQ.tsv lines |
| 4 | the gate runs the plain leafeq for every LEAFEQ.tsv row | `land_check.sh` step 7d asks `funclet_row.py` first; a funclet row that does not fit the rule is a stop |
| 5 | a parent that turns pick-any on purpose differs in its selection | kit file `HOME_CHANGE.tsv` and `home_change.py` (below) |

## What `--eh` compares

HEAD against new, under the rename map: name, size, characteristics (so the alignment too), bytes and relocations of the parent's section and of every
tied section; the COMDAT selection; the symbols these sections define and the `.sxdata` entries that name one of them. A `$L` / `$T` label counts by its
place, not by its number; when it stands in a section outside the group, that section is compared too. `.debug$*` is left out, as in objeq_rename.
FAIL when an object has no `.text$x` tied to the parent or the number of tied sections differs. No accepts (R1c alignment, data addend) go with it.
It prints the row's funclet (label and offset), every map line used and the number of other functions in both objects. It says nothing about those:
the strong-definition, definer and owner-link steps stay as they are, and step 4 still needs the funclet row at RELOCATION_MATCH.

## Which rows (`funclet_row.py`)

All of these; any other funclet row stays in step 7c:
1. the source is only the include of the parent's source, at HEAD and new, and the parent is the one the row's comment names;
2. the parent stands in the kit's OPTION_S.tsv, in either column. A line whose thin row is itself a funclet row does not count: every funclet row has
   such a line for its own parent, so with it the condition would always hold;
3. the kit moves a function into that unit. A unit that was whole at HEAD keeps its funclet rows in step 7c;
4. the head leaf in LEAFEQ.tsv is the parent's name: the parent's line of self_symbols.tsv, else its `// Leaf:`, and only last the funclet row's own line;
5. the comment gives the funclet's offset in the block.

## HOME_CHANGE.tsv

Columns address, from, to, rule; one line per row whose own COMDAT selection changes on purpose, only NODUPLICATES to ANY. The file only states a
change; for now it may hold the five reverb rows and nothing else (EXTRA_RULES 2026-12-22), and `home_change.py` holds their addresses. Under `--eh` the
difference is accepted when the parent is in the kit's rows.txt and its line is exactly what the two objects show; everything else has to be equal.
Step 7d measures every line of the file in the gate's own objects and stops when one does not fit or when STRONGDEF.txt has a CLASH line for the row.
A kit author puts the file beside KIT.tsv; the builder copies it into the kit.

## Tests (`test_output.txt`)

- `test_leafeq_eh.py`, 48 tests on small COFF objects, no compiler. FAIL as asked: a byte in a funclet, another destructor, another unwind state or handler
  in `.xdata$x`, a missing funclet, two in changed order, `.text$x` tied to another function, a missing tied section, pick-any against strong both ways,
  the alignment, a plain function, a parent in neither column, a parent with only the funclet row's own line, a whole unit; and for HOME_CHANGE.tsv: no
  line, a line for another row, the wrong direction, an unchanged selection, a parent that is no kit row, an address the file may not hold.
- The other ten tests of `naming_batch/`: the same results with and without the patch, all OK.
- Real parents: the 32 landed funclet rows under rows of B_REVERB_3A, HEAD objects against the draft's. All 32 compare equal, three of them with their
  HOME_CHANGE.tsv line. The rule lets 29 in; 0x012166E0, 0x012166EE and 0x01216710 stay in 7c, since their parents join a unit only in B_REVERB_3B.
- 60 landed funclet rows (every 23rd) against themselves, name and offset read from the row: 60 PASS.
- Plain leafeq, HEAD's tool against the patched one, on 362 LEAFEQ rows of 22 built kits, each as built, without the map, with a wrong leaf and HEAD against
  itself: the same output and exit code in all 1,448 runs.
- No kit was built and no gate was run with the patch.

## What it changes for other kits

- 339 funclet rows stand in LEAFEQ.tsv of 32 kits under `pending/` (one of them, NE2_CLASS_3A, is withdrawn) and were proven with the plain leafeq: step
  4 read the funclets, but nothing compared them with HEAD. Only 23 had their parent in OPTION_S.tsv. With the patch such a row stops when its whole object
  differs. The usual case is a
  parent whose class model or header changes without a unit, and for that there is no proof under rule 2.
- Kits already built with a funclet row in LEAFEQ.tsv stop in step 7d: of the B kits not landed yet, B_DSHOW_2 (13 rows) and B_SALREVERB_1 (1 row). On their
  objects `--eh` finds 11 of the 14 equal; in three of B_DSHOW_2 the funclet calls a renamed destructor that the row's LEAFEQ.tsv lines do not give.
- `funclet_self_lines.tsv`: 35 landed funclet rows whose self_symbols.tsv line is not the parent's name; some name another function of the parent's
  file (0x01216500), some an older name of the parent. For later; nothing here depends on it.

## Not changed

The `--decl`, `--hthin` and `--gthin` paths of the builder keep the plain leafeq; their rows are no funclet rows.

## Checked by B's main session

Applied on a clean copy of FullDecomp's tools: 48 of 48 tests pass, `bash -n land_check.sh` is clean. On the real object of 0x012167D0 every byte of the three compared sections
(138 + 21 + 36) was changed one at a time, and every relocation (17) was pointed at up to three other symbols: each change makes `--eh` fail.
