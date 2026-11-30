# PLAN2 samples and measurements (2026-11-30)

No compile was run. Everything here is a join or a text read over the repo at commit `0b668bb5c9`, plus one tracker run
(`naming_status.py --out trk --dump-rec rec.json`, 6 seconds). Scripts: `tools/`.

## S1. Denominator
Tracker run in this folder: total 64,210; open 21,087 = standin 8,424 + split_unknown 6,231 + split_fixable 4,119 + rtti_identified
2,170 + rtti_conflict 98 + split_pdb_multi 45. `classify.py` asserts one line per address and no duplicates.

## S2. Header concentration (PDB-target addresses)
- 4,688 of the 6,387 one-name PDB-target addresses have an engine header for the target class: 1,542 headers. Top 10 headers 493
  addresses, top 50 1,132, top 100 1,574, top 300 2,567; 622 headers have one address.
- Edit rows: 6,193 rows close 7,231 PDB-target address-edits; 25 rows close five or more, 717 close two to four, 5,451 close one.

## S3. Header text grep against HP30's compiled screen (calibration)
Open targets that HP30 screened (107), my `hdr_declares` (a regex for `member(` or `~` in the header text) against HP30's verdict:

| HP30 verdict | grep: not declared | grep: declared |
|---|---:|---:|
| yes | 16 | 6 |
| opt-in | 61 | 8 |
| no | 11 | 1 |
| inconclusive | 5 | 0 |

- The grep's "not declared" is wrong 83% of the time on this sample (77 of 93 are declared, mostly under a base-class macro that
  gives the destructor). The sample is destructor-heavy (HP30's pairs are mostly `??_E`), so it does not transfer to plain members.
- Conclusion used in the plan: missing declarations are rare (HP30: 12 of 240); the text grep ranks rows and never decides.

## S4. T3 reservations
- 3,605 lines, 3,456 with an address, 3,331 distinct addresses. Open addresses with a line: 2,676 (A1 1,230, B2 556, D2 211, E2 178,
  E1 111, E3 103, X 79, G2 71, others 137).
- Lines that name no open address and no wrong caller of an open address: 424 (`T3_STALE_CANDIDATES.tsv`): port 102, pick-any debt
  49, debt 46, shared-name cluster 30, standin_alias port 27, owner Alloc 17, identity 14, drectve unit 12, catalog 11, others.
  Only port / standin_alias / self respell / catalog (145) are proposed for a close without a per-line read.
- T1 targets: 1,338 have one wrong caller, 234 two, 161 three or more. A T3 line sits on the target for 1,230 of them, but on a wrong
  caller for only about 420 (`wrong_binders.json` x T3 columns 2 / 3).

## S5. T1 census (NF522) against today's T1 set
1,361 census targets, 1,356 still T1. Worst-caller verdict per open T1 function target: needs_port 571, other 355, held_t3 323,
hdr_unincluded 72, already_pdb 15, tryable_shape 6, template or `??_G` 8, stale 5, held 1; 152 not in the census (plus the 225
unlanded `??_7` targets, which the census never held).

## S6. Hidden slot exposure (HP27 sandbox, 2,400 of 21,592 input rows)
Join of `evidence/i3/p12/tadd_other.tsv` (4,642 pairs) and `trkdiff_ot.txt` with today's rec dump:

| Today's status of the target | Status if the pair is recorded | Targets | Emitter rows | Pairs |
|---|---|---:|---:|---:|
| agree_pdb | split_fixable | 1,052 | 642 | 1,391 |
| agree_pdb | split_pdb_multi | 533 | 203 | 575 |
| rtti_identified | split_fixable (no change in work) | 628 | 471 | 691 |
| rtti_identified | no change | 571 | 541 | 575 |
| agree_unverified | split_fixable (a PDB name appears) | 412 | 339 | 508 |
| agree_unverified | split_unknown | 272 | 261 | 277 |
| standin | split_fixable (a PDB name appears) | 77 | 53 | 92 |
| other | | 267 | | 533 |

- agree_pdb targets that would leave: 1,585, carried by 694 distinct emitter rows (1,966 pairs). Four emitters carry 305 pairs:
  0x0055A9C0 NUISystem::CDraggable ctor 82, 0x0053B7F0 ~CList 78, 0x00545720 CSpellContainer ctor 77, 0x005483C0 ~CMovie 68. 359
  emitters carry one pair.
- 511 of the 694 emitters are themselves agree_pdb today: the row is "done" and its vftable is not.
- 15 standin and 12 rtti_identified targets of the sandbox have become agree_pdb since HP27 ran.
- Lower bound only: 2,400 rows compiled, 1,151 prefilter rows and 18,041 `virtual`-text rows not yet.

## S7. SLOT_PDB_CLASSES (1,283 pairs) and HP30's screen against today's status
- By kind and status: port_onto_header 532 (rtti_identified 275, agree_unverified 139, standin 65, agree_std 16, agree_pdb 15,
  split_unknown 9, agree_descriptive 8, rtti_conflict 4); header_lane 396 (rtti_identified 236, agree_unverified 128, standin 20,
  other 12); unclassified 231 (rtti_identified 108, agree_unverified 95, other 28); folded 60; not_respell 59; same_scope 5.
- HP30's 240: yes 56 (rtti_identified 22, agree_pdb 16, agree_unverified 16, agree_std 2), opt-in 161 (agree_unverified 87,
  rtti_identified 68, other 6), no 12, inconclusive 9, nocompile 1, no@screen 1.
- NF525's screen of the 532 port_onto_header pairs (PORT_SCREEN.tsv, HEAD 612dcb5e1f): candidate 322, t3 118, inherited_slot 64,
  folded 12, fixed 11, header_lane 3, stay-off 2. Open addresses: candidates 192; screened out 142 (t3 109, inherited_slot 29,
  header_lane 2, folded 2). Calibration: NF525 4 of 4 probed rows ported; with NF524, 18 of 22.
- So the two in-flight pools hold 284 open addresses (192 + 92) and about 240 agree_unverified ones.

## S8. agree_unverified (3,716) against NF498's triage, disjoint, in this order
funclet block 604; pdb_letters 278; pdb_sig 493; pdb_scope 241; pdb_cc / classkey 11; a PDB slot name 312; CODA range 388;
unlanded datum 277; another source 30; no hint 1,082. NF498's 442 letter rows: 146 are agree_pdb now (NF505 / NF506), 296 remain
(278 after the funclet and slot lines take theirs).

## S9. The funclet block (source grep of every row; `funclet_kind.json`)
- Addresses 0x01210000..0x0122D000 in the rec dump: standin 1,457, agree_unverified 604, agree_std 153, agree_descriptive 15,
  unmeasured 6, agree_pdb 3, split_unknown 2. The lowest landed address there is 0x01210A00.
- Grep of each landed row's source for a line starting `// EH unwind funclet @`, and whether every code line is an include of
  another row's source ("thin"):

  | Rows in the block | funclet line + thin | `__ehhandler` + thin | neither |
  |---|---:|---:|---:|
  | open, not `_$E<n>` and not a tail thunk (768) | 731 | 0 | 37 (dynamic initializers; moved to D1a) |
  | open `_$E<n>` (424) | 0 | 0 | 424 (3 thin) |
  | open tail thunks (267 in the block) | 0 | 0 | 267 |
  | agree_unverified (604) | 569 | 32 | 3 |

- So P0a's yield is 731 open + 601 unverified. The tracker reads the parent's self as the thin row's spelling, which is why the
  status follows the parent.
- Not checked against the PE section table; the block is confirmed by the row comments only.

## S10. rtti_conflict (98) and split_pdb_multi (45)
- 75 conflicts: the self is a PDB name, the RTTI name is another class's PDB name (`??_G` 45, `??_E` 26, FinishAction 4): fold
  candidates. 71 carry a `route4-identity` T3 line. 34 are in SLOT_PDB_CLASSES as `folded`.
- 23 conflicts: same class, another letter or member (destructors 14, members 9): class units.
- `fold_list.tsv` holds one line (0x00A01C10). NF503's fold tool gave 0 of 44.

## S11. The no-PDB tail (14,655)
- standin 8,424 (one spelling with a stand-in marker): no records-only close is possible.
- split_unknown 6,231: 5,688 have at least one marker-free spelling, and for 3,913 that spelling is the self (callers-only work):
  C2 1,795, D2 658, X 544, F 515, C4 187, C2s 144, C3 70.
- STL instances with two or more spellings (1,928): all spellings std 765 (an element-type disagreement), some std 1,151, none 12.
- Unlanded no-PDB targets (711): 307 are `??_7` of a stand-in class; 21 of those sit at an RTTI vftable whose class has a PDB `??_7`.
- Landed no-PDB functions that sit in an RTTI vftable slot: 332 (D2 197, X 135): the class is known for these.

## S12. Self-edit classes (2026-11-29 inventory, 3,016 rows) today
access_only_unique 726: agree_pdb 272, agree_unverified 218, open 226. signature_unique 1,743: open 1,128, agree_unverified 379,
done 236. signature_overloads 530: open 345, agree_unverified 127. So NF490 / NF491 took the easy part; the residue is what gen499
measured at 63 of 1,244.

## S13. Yield bases used in the plan (all from the round table and hand-backs)
| Shape | Measured | Where |
|---|---|---|
| port_onto_header, screened rows | 14 of 18 rows, +15 | NF524 I1 |
| header already emits `??_G` | 15 of 15 rows, +18 with two Def rows | HP29 |
| virtual letters by generator | 46 of 50, 88 of 94 | NF505, NF506 (spent) |
| access letters | 0 of 64 | NF504 |
| self retype, easy families | 87 rows, +60 | nf491 |
| member renames by generator | 63 of 1,244 | gen499 |
| made-up-class regeneration | 15 of 855 | HP6 |
| T1 rename-only | 3 rows in two rounds | NF521, NF522 |
| fold by compile | 1 of 1 by hand, 0 of 44 by tool | R501-3, NF503 |
| tracker rules | 78 + 28 + 15 + 46 | R498-2, R501-1, R502-4, R500-4 |
| records only | 120 | 2026-11-29 |

## S14. Smaller counts used in the plan
- **Header halves:** P4 + P5a rows with a header: 2,622; median header name `CFileFormatBrush`. Cut at `CF`: 1,308 below, 1,314 at
  or above. (A cut at `CT` gave 2,171 against 451.)
- **P5b:** 439 addresses whose target class has no engine header on any scope component: 288 classes; the largest has 11 rows.
- **Unverified `pdb_scope` (241):** 3 rows include their class's header, 34 do not, 204 have no header named after the tracker class.
- **Port rate bases:** screened 18 of 22 (82%); unscreened local-model ports 12% (HP7), ceiling 53 of 252 (HP9).

## S15. Departures (recorded)
- Several of my shell commands redirected stderr to `/dev/null` (`2>/dev/null` on `ls`, `cat` and `find`). That is a redirect outside
  my folder. Nothing else was written outside the folder.
- No git, no `rm`, no `sleep`, no compile. `/dev/null` was never the file argument of cp, mv or sed -i.
- One `sed -i` and several scripts rewrote my own files in this folder only.
