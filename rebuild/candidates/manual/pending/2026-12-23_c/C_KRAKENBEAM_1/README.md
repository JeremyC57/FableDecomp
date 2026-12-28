# C_KRAKENBEAM_1: CTCKraken::EndAttackBeam joins the file of SetMode

Account C kit, made on C's second machine. 7 rows, 1 new test, no shared header, no switch, no flag. No own function changes a byte. Built with VC7.1 RTM (cl 13.10.3077) at 51f78e4007, gated at 8fbb71bd77.

**Copies that differ from their home** (uc_count.py): used: 0 total / 0 new; unused: 0 new.

**On top: what needs reading**

- **One row goes from section alignment 1 to 16: 0x007FC800 `CTCKraken::EndAttackBeam`** (rule R1e, owner 2026-12-28). rebuild/oracles/pad_align.tsv lists it with the symbol this kit gives it. Fable.exe has filler (0xCC) before it, 0x007FC7F6 to 0x007FC7FF, and behind it, 0x007FC817 to 0x007FC81F. At HEAD the row had a `#pragma optimize("s", on)` of its own; Fable.exe does not support it, and it is gone.
- **0x007FC730 `CTCKraken::SetMode` has alignment 16 at HEAD and 16 now.** The rule would not hold for it (the function before it, 0x007FC710, ends where it starts), and it is not needed. The five other rows have 16 before and after as well.
- **Seven rows.** The file of 0x007FC730 gets one more function. 0x007FC800 includes it now, as 0x007FC6F0, 0x007FC710, 0x007FC7A0, 0x007FC7D0 and 0x007FC820 did before; the objects of those five are rebuilt because the file they include changes. In their own text only a comment changes: it names the lines of the function in FableWin.pdb.

## 1. What changes, and why

| Row | Function | Its bytes, equal | Lines in FableWin.pdb, all in tc_kraken.cpp | Now |
|---|---|---|---|---|
| 0x007FC730 | `SetMode` | 104 | 75-98 | the file also defines `EndAttackBeam` |
| 0x007FC800 | `EndAttackBeam` | 23 | 551-553 | includes the file of 0x007FC730 |
| 0x007FC7A0 | `StartLowAttackBeam` | 38 | 537-540 | comment only |
| 0x007FC7D0 | `StartHighAttackBeam` | 38 | 544-547 | comment only |
| 0x007FC820 | `SetPhase` | 180 | 46-72 | comment only |
| 0x007FC6F0 | `InitTentaclesOnly` | 32 | 172-178 | comment only |
| 0x007FC710 | `InitTentaclesAndHead` | 32 | 182-184 | comment only |

- **`EndAttackBeam` is `SetMode((EKrakenMode)3)`,** which the compiler expands here, as it does in the two functions that start the beam. At HEAD the row wrote the expanded steps out by hand: the mode, `KillBeamEffect` 0x007FB870, `KillTentacles` 0x007FB1C0. For that SetMode has to stand in the same file.
- **Name:** `?EndAttackBeam@CTCKraken@@QAEXXZ` in Ego_r.pdb, FableWin.pdb and Ego_d.pdb, one function, no overload. No row changes its name; unwind rows of renamed parents: 0, all in the kit.
- **Who calls it** (refs.py: calls, jumps, stored addresses): 0x00923FA1, 0x00923FB6, 0x009243F1, 0x00924406, 0x009245E1, 0x009249F7.

## 2. Evidence

- **Before the build, on trial objects:** own functions equal in 7 of 7 rows; strong-definition check 0 clashes; clash check 0 pairs; class tables 7 of 7; call targets 56 functions compared, 0 new differences; local class models 0 new. Rows outside the kit that include a source of it: 0.
- **On the built objects:** access letters of every name in the objects against the PDBs (access_def.py): objects 7 of 7 missing none | names with another letter 0. The used copies are the same as above.
- **Marks that steer expansion:** none in the seven files.
- **Tests:** 0x007FC800 has a new one. It runs the row's own function from the row's object and checks both calls, their order, and that only the mode changes. The six other rows keep their landed tests; all run the new objects and pass. Tests outside the kit that take in a source of it: 0 (logs/testinc.log). No stand-in of a test is shadowed by the C library (altstage.py).
- **Control:** the one number in the function, the mode, changed in the object: the test notices it.

## 3. Not checked

- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Order: 0x007FC730 stands before 0x007FC800 in link_order.txt already.
- Queue subject: `land: CTCKraken::EndAttackBeam joins the file of SetMode (C_KRAKENBEAM_1)`
- Body: `The function is SetMode with mode 3, expanded, as in Fable.exe. Its section alignment goes from 1 to 16, for which Fable.exe has the filler. No own function changes a byte.`
