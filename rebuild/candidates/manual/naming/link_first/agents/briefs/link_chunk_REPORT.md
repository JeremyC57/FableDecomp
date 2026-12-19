# Link-blocker chunk through pipeline5 (P1, 2026-12-18)

Prove only. No kits went in. D2/D3 wait for the owner's ruling. Rows owned by other lanes are in handoff/<owner>.tsv.

## Head re-check (head objects, COFF scan in coff_head.tsv.gz)
| class | open | fixed at head |
|---|---|---|
| D1 duplicate (both copies real code) | 383 | 2 |
| D2 row carries another row's function | 2,963 | 13 |
| D3 helper defined in several rows | 171 | 4 |
| W1 / W2 / W2s / W3 wrong bindings | 1,873+ (W2 142+217, W3 533) | 1 |

## D2/D3 by owner sub-class (items)
- D2: (i) same class 878; (ii) other class, copy identical 957; (iii) other class, copy differs 481; mixed 647.
- D3: (ii) 95; (iii) 76.
- Census of the copy row's retail leaf:
  - D2: (i) calls_home 411 / leaf_no_ref 1,625; (ii) 671 / 2,774; (iii) 355 / 1 calls_other / 880.
  - D3: (ii) calls_other 118 / 127; (iii) calls_other 78 / 91.
  - For D3, calls_other means the copy is its own function at another retail address. That is a naming item, not a collapse.

## Edits proved (copy row's leaf unchanged, CHECK2.tsv)
- Pass rule: inline counts only when the home is not a strong definition. Otherwise the result is needs_home_change.
- Link test: inline against a strong home gives LNK2005 both before and after the edit (Move 008f0eb0, ClearHandles 00b2f9f0, IsProperSubsetOf 00ad9770). decl clears it (Alloc 00d9f650: LNK2005 before, rc 0 after).
- Copies:
  - D2 (i): decl 622, inline 23, home change 355, fail 453.
  - D2 (ii): decl 61, inline 5, static 68, home change 141, fail 1,052.
  - D2 (iii): decl 16, inline 11, static 7, home change 39, fail 186.
  - D3 (ii): decl 19, home change 48, fail 23.
  - D3 (iii): decl 1, static 1, home change 21, fail 40.
- Items:
  - D2: every copy passes 98; passes with a home change 513; not all copies pass 2,352.
  - D3: every copy passes 8; passes with a home change 33; not all copies pass 130.
- The FB310 home change (header opt-in plus a thin row) would touch 429 homes.
- Not proved:
  - definition comes from a header: 1,842 copies, 300 distinct headers, 718 copies with no header found;
  - leaf missing from the head object: 962;
  - templates and operators: 754.
- Excluded: 431 copies whose row is an Option S parent.

## Names for the wrong bindings and D1 (handoff/*.tsv)
| status | count |
|---|---|
| proven (2+ map source families, or vtable / RTTI / library) | 99 |
| best-guess (caller spelling or map "ref" only; PDB-set names keep basis pdb) | 802 |
| hold: decisions_check | 894 |
| hold: 2+ real spellings reach the target (ICF / shared) | 330 |
| hold: byte-identical target, caller-only name | 340 |

- By owner (lines): P1 196, P2 438, P3 1,355, CODEX 377, none 99.
- decisions_check over the 901 proven and best-guess lines: all pass.
- Accuracy samples:
  - map-proven: 15, about 13 plausible; the 2 doubtful were "ref"-only, now best-guess;
  - a mixed sample of 30 (25 caller spelling, 5 map): 24 agree, 4 plausible, 2 doubtful;
  - the doubtful two: 00493617 (operator= named as a copy constructor, still best-guess) and 00b2ec80 (now held as byte-identical).
- Class projection (best status among a binding's rows):
  - W1 proven 43 / best-guess 589 / hold 1,283 / none 51.
  - W3 proven 32 / best-guess 43 / hold 412 / none 47.
  - W2 proven 2 / best-guess 112 / hold 26.
  - W2s proven 5 / best-guess 41 / hold 104 / none 67.
  - D1 proven 16 / best-guess 54 / hold 89 / none 226.

## Pipeline yield on the naming decisions
- 1,609 decisions passed decisions_check. Triage: template 889, touches several rows 284, A 122, R 103, rest H.
- prove_r: 0 (token-edit or respell failures).
- autoport A: 21 proven of about 230 tried (P1 3, P2 16, P3 1, CODEX 1).
  - Main failure: compile errors in the generated declaration port (A:compile 73 of the proven and best-guess lines).
- Kits: 0.
  - P1's 3 autoport-proven rows (0057a43e, 00b2af50, 00b84290) have PDB-set names reached only through caller references.
  - Under the map-proven-only rule they are best-guess, so they wait for main's word.

## Kit attempt and the wall behind W1 (after report 2)
- Main's ruling: kit P1's 3 autoport rows as best-guess. P1_LINKW1_1 was built that way: 3 proven, 3 moves, basis pdb in DECISIONS, and 3 DESCRIPTIVE.tsv adds with basis `one-source:pdb-set-name-address-from-callers`.
- The gate stopped at step 2, the strong-definition pre-check (S2_CST-2):
  - after the rename, the self row is a strong definition;
  - landed caller rows already carry pick-any copies of the same name (0057fb86 / 0057fbbb / 0057fbf0, 00b2b050 / 00b2b9b0, 00b84470), from in-class bodies in their local class models.
- Fix: the D2 decl edit in those caller rows, which waits on the owner's ruling.
- Prediction from the head COFF scan (handoff/rename_clash.tsv; only the chunk's 11k objects were scanned, so these are lower bounds). Lines whose new name is already defined by another landed object:
  - proven 58 of 99;
  - best-guess 620 of 802;
  - hold 1,417 of 1,564.
  - Of the 21 autoport-proven rows, 14 clash. The 7 clean ones all belong to other owners: 005fad30 CODEX; 004af280, 006a4cf0, 007283f0, 00749dc0 (doubtful name), 009a52b0, 009a52c0 P2.
- So most W1 / D1 renames cannot land until the D2 decl edit is allowed. The D2 ruling gates the naming yield too.

## Step 4: the A:compile failures (83 rows)
| failure | rows |
|---|---|
| callee stand-in: the method is missing from the shared header (`sub`, `X_<addr>`) | 15 |
| stand-in data field name not in the shared header | 14 |
| type mismatch against the shared header (C2440 / C2664 / C2451) | 14 |
| syntax or undeclared type in the port (C2143 / C2501 / C2653) | 14 |
| the header already has an inline body (C2084, an FB310 case) | 8 |
| identifier not found (C3861 / C2065) | 7 |
| other | 11 |

- Each needs a hand mapping of stand-ins to real members, or a header opt-in for a callee.
- None is a quick tool fix, and most would then hit the S2_CST-2 wall above.
- Not attempted further.
