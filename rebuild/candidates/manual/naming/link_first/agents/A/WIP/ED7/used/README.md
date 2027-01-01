# Used copies that do something else than Fable.exe (ED7, 1 January 2027)

State: read-only work, nothing built, tree clean at 132da673a0 (1a566b6d20 landed in it). Source: RS4's 918 pairs (research/RS4/COPIES_CAUSES.tsv, used and "differs" or "not decided").

## Result
| | pairs |
|---|---|
| RS4's pairs | 918 |
| left out, rows of ED6 (ed6_rows.txt; no MovieBase pair among them) | 13 |
| mine | 905 |
| copy gone from the object | 234 |
| copy equal to its home in Fable.exe | 479 |
| still differs or calls a name without an address | 192 |

The 192 (TABLE.tsv, one line each; 155 used by the row itself, 29 through other functions of the object, 8 not used: column `used`):
| class | pairs | rows | functions |
|---|---|---|---|
| A real fault | 87 | 79 | 77 |
| N code right, only a name without an address (cannot be linked) | 16 | 11 | 10 |
| B latent: nothing in the object uses it (4), or a missing null test on a field that is not expected to be null (1) | 5 | 5 | 4 |
| C same behaviour in another form | 83 | 69 | 70 |
| C? read by calls and texts only (005eeff2 in 005f519f) | 1 | 1 | 1 |

N is a class I added: main's A/B/C has no place for a copy whose code is right and whose only fault is a wrong name.

## Way taken
* All 686 rows of the 905 pairs were compiled at 132da673a0 with their own flags (comp.sh). No older object was used for any row.
* scan.py compares each copy with Fable.exe (bytes, call targets, constants); names come from self_symbols, reloc_bindings and the Leaf lines. SCAN.tsv has all 905.
* emu2.py ran RS4's emulator on the 192 (EMU.tsv): 97 differ, 64 same, 31 undecided. The emulator is support only. It said "same" for 0094b490 in 00947eb0, which tests other type flags (7, Fable.exe 0x807), and for 006cb200 in 006ca850, which copies a vector as three words.
* Every one of the 192 was then read against the instructions of Fable.exe as a difference list (brief.py: fields, constants, calls; it leaves out jumps and compares of two registers; cnt.py: calls per callee; nowhere.py: callees without an address). Pairs where that left a question were read line by line (sem.py, show.py). masks.py compares the type flags of all thing searches. sweep.py counts the conditional jumps of the C and N pairs; each pair with another number was looked at again; that moved 00518340 in 0050a650 from C to B.
* "gone" means: no function under the name or any name bound to the home is in the object. gone.py looked for functions without an address that the rows reach instead: none replaces a gone copy. The undefined names there are deleting destructors, a vtable name, and __destroy_aux<C3DVertex2*> and __destroy_aux<C3DVector*> in 00a91640 (in A7).

## Limits
* Class C: the emulator says "same" for 44 pairs, "undecided" for 21 and "differs" for 18; the class rests on the difference list, not on a line-by-line reading of each of the 83. 005eeff2 (1797 instructions) was compared by order of calls and texts only.
* "Through others" means a chain of references inside the object (column reached_by). Whether the game reaches the call was not examined.
* RS4's list is of 23 December. The newer scan (plans/R2/R5/USED_COPIES) has 982 used unequal pairs with no behaviour verdict and 1130 marked "class table"; they are not in this table. 4576 more carry "same", a verdict that was wrong in the two cases above when the emulator gave it. I did not check where the scan took its "same" from.

## Files
TABLE.tsv, KITS.tsv (proposal, with the last claim line of each row at d6e1055dcc), SCAN.tsv, EMU.tsv, verdicts.py (the verdicts as typed), trial/C_USED_1.patch (not applied; tried outside the tree by trial1.py, trchk.py, masks2.py).

## Class C pairs for which the emulator says "differs" (18), and why I keep them in C
free(0) where Fable.exe skips the call: 0042ab73 00464ace 0076ada0. New block in place of a kept larger one: 00515320 0051bcd0. Runs stopped at an unnamed callee, a limit or a fault on made-up memory (length 0, end before begin, 2 billion elements): 004aa140 004aa190 00436ac0 00440990 0051d630 009b4030 009b4e20 009b4eb0. Mode above 4, which the class does not have: 004859ad in 00b0d360 and 00b1a870. Pointer not cleared in an element that is destroyed: 005b26e9. Order of two GetPItem calls on two different pointers: 0074cee0. 00437210 in 00646762: the same calls and the same stores read line by line; I did not find what gives the emulator another not-a-number value.
