# NF506 item 1: the virtual letters scaled (R504-1, NF505's generator and gates, no hand edits)

## Re-screen at HEAD (2026-11-29 18:41, after the coordinator landed NF505 S1 / V1 / V2 / HS)
- The 94 prescreened rows outside NF505's pilot (NF505 work/pre_V/PRESCREEN.tsv READY minus pilot50.txt) re-screened with
  letters505 (LETTER_KINDS=virtual) against a fresh tracker record (tracker/ns506.py, work/trk_base0): **94 / 94 READY** (no stale row,
  no T3 / claim / lock / hold / thin / identity hit). Every new spelling is in both PDB name sets (basis pdb2): DESCRIPTIVE.tsv has no
  letter line.
- Compiled census (no locks, symbol cache from NF505): C4 (47 old spellings + their 2 table witnesses, ref_scan491), C5 (43, ref_scan491),
  C6 (the 4 TOO_MANY OnCreate / FrameUpdate / Update symbols: ref_scan505 `--no-hdr-waive --hdr-report`, R497-4; every header
  declaration `virtual` and bodiless, batches/V5/evidence/HDR_DECL.tsv; each self is found, the positive control). 0 NOT_COMPILED,
  0 locked-not-compiled.

## Batches (lgen505 plan / gen, gen505 lock / finish with CENSUSV=censusv505, chain505; rows <= 50 each)
| Batch | Targets | Generated | Accepted | Held (sub-shape, route) | Tracker dry run (same tree, catalog lines first) |
|---|---:|---:|---:|---|---|
| V3 | 47 (C4) | 45 | **41** | gen 2: caller edit Q -> U refused (F506-1); gates 4: layout, the base comes from the shared header engine/CTCPhysicsBase.h, which has no vptr (F506-2) | exactly 41 agree_unverified -> agree_pdb, 0 new splits |
| V4 | 43 (C5) | 43 | **43** | - | exactly 43 agree_unverified -> agree_pdb, 0 new splits |
| V5 | 4 (C6, scoped census) | 4 | **4, HOLD** | every gate passes, but its census was scoped on the NEW spellings too; the unscoped new-name census (R505-1) has 2,029 candidates, 1,743 uncompiled: V5 waits on it | exactly 4 agree_unverified -> agree_pdb, 0 new splits |

**Rate: 88 of 94 pass every gate run (94%); 84 land now (V3 + V4), V5's 4 after the unscoped new-name census**; per batch 87% / 100% / 100%, all above the 60% bar. The 6 held rows are two known sub-shapes, each with a
route (FOLLOWUPS F506-1, F506-2).

## Gates per batch (evidence in batches/<b>/evidence/)
vland HEAD = new (MATCH / RELOCATION_MATCH PASS); r449d strict HEAD v new not worse; objgate ALL_EQ with `.drectve` (gate505); clang record
layout SAME (layout505, R484-1); name_gate NO_WORSE like for like (namegate505); census of the old spellings NONE outside the unit and the
new-name census clean (censusv505 / newname491: 0 conflicts, 0 includers); pk 0 NEQ (pkgate438, HEAD leaf fixed: NOTES); batch /FORCE link
0 -> 0 duplicates; callee differential and absolute PASS, `??_7` / `??_G` definers equal with the planted control flagging (rgate504);
table re-derivation (every GONE line is a held row's; V4's 3 HEAD-only hidden bindings are F506-3: their targets 0x004C7AE0 / 0x006666A0 / 0x00A0BEB0 have no self_symbols line and are in no NF505 batch, so rgate's absolute check, which compares a callee against an agree_pdb self, has nothing to compare them with, and the differential check sees them on both sides); LEAF_RAW_EQUAL.tsv (leafraw506)
all RAW_EQUAL; SLOT_CHECK.tsv (slotcheck506, RHP7-10) all OK; definer link (deflink506 + deflink504, the planted copy's strong
definitions stated in deflink_expect.txt before the run) in each batch's link_<b>_def.txt / link_<b>_plant.txt. No row has a
datum_witnesses / einit_anchors / einit_thunks line (hash lists untouched). Every self row carries a full `// Leaf:` line; head/payload.json
is the HEAD payload of the accepted rows; orig/ was checked equal to HEAD just before each chain (origcheck506).

## The rest of the 180 (F505-5)
- **Destructors (19, `??1X@..QAE@XZ` -> `UAE`):** their own sub-shape (work/dtor19.txt). Route: R487-1 / R499-6 per class, one unit each
  (the destructor row, its `??_G` deleting-destructor emitter, the `??_7X` definer set equal with a planted control); access505's
  `?name@scope@@` claim parser does not take a special member. Not generated (no hand edits).
- **Caller Q -> U (3 targets incl. F505-4's 0x00852160):** closable by a tool change (F506-1: allow Q -> U in `--pairs` when every call is
  base-qualified), as a second wave on top of the landed V3 / V4 rows.
- T3 5 (reserved), no own-class vftable slot 5 (0x0055B9F0, 0x008529D0, 0x008FAA80, 0x008FADB0, 0x008FAF70: identity research under
  RHP7-10), claimed elsewhere 2 (identity), no near PDB symbol 1, declaration not at line start 1 (0x005401B0: a one-line made-up slot
  model, `Slot000..`; a row port, not a generator gap).
