# TOOL_STATIC_SELF: a file static may take a name that another address has

`static_self.patch` changes `naming_batch/respell_batch.py` and adds `naming_batch/test_static_self.py`. Base: HEAD `38218663d8eedf35492acf131d41acab3ee6f370`.
Apply with `patch -p1` at the repo root (dry run clean on that HEAD). No kit was built.

## Reason

Row 0x00C5C130 is the 2D voice file's own static copy of `sal_levelToGain`; 0x00C54AE0 is an external function of the same name. VC7.1 decorates
both as `?sal_levelToGain@@YAMH@Z`, so the name cannot tell them apart, and step 4 of `build()` refused the row ("second target"). Its description
limits the rule to an external P. The landing already reads it this way: `reloc_identity.py:90` accepts a second address when the object defines
the symbol with storage class 3.

## The five conditions

| # | condition | where it is met |
|---|---|---|
| 1 | class 3, defined in a section, read from the new object | `static_self`: `cls == 3 and sec > 0` on `nsy`, the symbol table `objsyms` reads from the new object |
| 2 | self pairs only | `static_self`: the line's self flag, x = the row's self at HEAD, target = the row's address; any other pair is refused as before |
| 3 | no external symbol of the same name | `static_self`: every entry of that name must meet condition 1; one external, weak or undefined entry refuses |
| 4 | both places, self only | old line 659 changed; old line 546 left alone, see below |
| 5 | test | `test_static_self.py`, 9 tests, among them the three asked for |

Line 546 (`--hthin`, thin homes) is unchanged: no self pair reaches it. The loop skips the pair whose old name is the row's self first (line 537;
the self goes by the HTHIN line's `new_leaf`), and line 560 later refuses any home that is not pick-any, so a static fails there anyway.

`handed_over` still runs first, unchanged. A row that passes by the new rule prints one line with the other address.

## Tests

- `test_output.txt`: 9 of 9 pass. The test runs the text of step 4 of `build()` on small COFF objects it writes itself; no compiler.
  Eight changed copies of the tool, each with one part of the rule taken out, all fail it, and so does the file at HEAD.
- `existing_tests.txt`: the 7 existing tests of the folder give the same result before and after (16 skips in `test_decl_route.py` both times).
- On the real draft object `static_self` is True; on the object of 0x00C54AE0 (external) it is False.

## Later steps, for this row

The draft object defines the name once: class 3, section 24, 109 bytes, no external entry. "Run" = the script itself was run on that object or on a
scratch copy of the tables; "read" = by reading only.

| step | result | how |
|---|---|---|
| rest of `build()`: lmap, objeq_rename, leafeq, pk_all | passes. objeq fails (the object is now the whole unit), leafeq passes (109 bytes, 2 relocations), 0 NEQ | run |
| gate 3c `self_multi_check.py` | passes, because 0x00C54AE0 has no line in `self_symbols.tsv` | run |
| gate 4 relocation check, leaf | right function read, 109 bytes, no finding. The landing's strict run itself was not run | run in part |
| gate 4c `calltargets.py` | 0 BAD | run |
| gate 6b `strongdef_check.py` | 0 clashes. It lists external definitions only (line 66), so the new self gives the note NOCOPY (line 441), not a stop | run |
| gate 7 / 7b link | the draft object with the object of 0x00C54AE0: no LNK2005. Control, 0x00C54AE0 linked twice: LNK2005 | run, two objects |
| gate 7c, 7d | 7c skips a LEAFEQ row; 7d is the leafeq above | read, run |
| census worker `drv.py` | its two readers take the static self; binders are keyed by (symbol, address), so two addresses are no conflict | read, readers run |
| tracker `naming_status.py` | 0x00C5C130: split_unknown to agree_unverified; 0x00C54AE0 stays agree_descriptive; no other row moves | run |
| gate 8 | **stops unless the move is entered by hand**, see 1 | read |
| `link_first/gen/gen_cut.py` | takes external definitions as homes, so the name is not a shared name | read |

What can refuse:

1. `kit/land_check.sh:624`: a tracker move that is not in EXPECTED_MOVES.tsv is UNEXPECTED. The builder predicts only agree_pdb and agree_std
   (`respell_batch.py` 825 and 827 at HEAD), so it writes no line for this row and reports one mismatch in FINDINGS.tsv (line 1160). This holds
   for every respell to a name no PDB has, not only for statics. The kit needs the line `00c5c130 split_unknown agree_unverified`, or
   `agree_descriptive` when it also adds a DESCRIPTIVE.tsv line for the row (tried: the tracker then reads agree_descriptive, 0x00C54AE0 unchanged).
2. `descriptive_check.py:65` and `:70`: with that descriptive line the two FAIL lines DUP_SYMBOL and SYMBOL_ELSEWHERE come up for 0x00C5C130. No
   script of the gate calls it, and it already prints 2,710 FAIL at HEAD, one of them for 0x00C54AE0 and this name.

Not for this row, but for the next static self:

3. `kit/self_multi_check.py:35`: stops when the other address does have a `self_symbols.tsv` line (tried with one added). It counts by name and
   does not read the storage class. The kit's SELF_MULTI_OK.tsv is its own way out.
4. `naming_status.py:935` and `:1111`: a name that is the only spelling of two addresses which both read agree_unverified (or agree_std) makes both
   stand-ins. Here 0x00C54AE0 is agree_descriptive and is not counted. A static whose name the PDB file-static lists have is exempt.
5. `kit/lmap.py:39` keys label maps by external functions only, so a static self with a jump table may get no `$L` map. This row has none.

None of these was changed.

## Not run

The kit build, `land_check.sh` as a whole, the strict landing check, steps 1, 2, 3b, 3d and 6. The draft folder has the source only; the object used is
the one the same agent built from the same text (it differs in the final newline).
