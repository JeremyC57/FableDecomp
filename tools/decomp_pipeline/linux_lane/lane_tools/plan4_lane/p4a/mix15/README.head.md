# PLAN5 kit P4A_MIX15: agent A round-15 resume queue, 7 tracker moves (one mixed kit, coordinator ruling 4)

Staged and gated; nothing is landed. PLAN5 agent A, round 15. One mixed kit of three resume items, as the coordinator allowed (the P4A mix1
precedent): the items together come to 7 moves (at least 5 required), each changed header is named under "Header claims", and no two items touch
the same header. Every decision is in `DECISIONS.tsv` (`decisions_check.py --pending --rows`: all pass).

- Gated on origin tip GATEDAT (`logs/GATED_AT.txt`, `logs/land_check.log`). The last line is `KIT_P4A_MIX15_GATES_PASS`.
- **Queue subject:** `land: agent A resume queue, 6 PDB-hint selves onto their two-PDB virtual spellings and one RTTI deleting destructor made a thin row, 7 tracker moves (PLAN5 kit P4A_MIX15)`
- **Body:** `0x007F77C0 becomes CTCActivationReceptorBase::OnSerialise through a guarded F1-H1 opt-in in engine/CTCActivationReceptorBase.h; the CPSCSplineBase / CPSCSpline / CPSCSingleSprite WriteBinary trio (0x00B21630, 0x00B1AFF0, 0x00B06060) moves onto the const reference virtual; 0x008D4720 becomes an Option S thin row of 0x008D4740 (??_GCGameScriptThing); 0x008ED2B0 becomes protected virtual CTCContainer::OnSerialise, with binder 0x0074E240 ported onto engine/CTCContainer.h's opt-in FABLE_RETAIL_CTCCONTAINER_ONSERIALISE (option a). 6 reloc_bindings lines (4 replace, 2 add). 1 T3 line (0x006AF700).`

**Tracker moves: 7.** EXPECTED_MOVES.tsv equals the tracker dry run (`logs/TRACKER_DRY.txt`); step 8 checks it. No address gains a spelling.

| item | address | from | to | kind |
|---|---|---|---|---|
| 1 | 0x007F77C0 | split_unknown | agree_pdb | C7 PDB hint, header opt-in (F1-H1) |
| 2 | 0x00B21630 | split_unknown | agree_pdb | C7 PDB hint, pass_kinds binders/split |
| 2 | 0x00B1AFF0 | agree_unverified | agree_pdb | F1 PDB hint (binder of 0x00B21630) |
| 2 | 0x00B06060 | agree_unverified | agree_pdb | F1 PDB hint (binder of 0x00B21630) |
| 3 | 0x008D4720 | rtti_identified | agree_pdb | E1 RTTI deleting destructor, Option S thin row |
| 3 | 0x008D4740 | split_fixable | agree_pdb | B5: its last stand-in binder (0x008D4720) is gone |
| 4 | 0x008ED2B0 | split_unknown | agree_pdb | C7 PDB hint, header opt-in (option a) |
| | **per kit** | | **7** | passed 7 / failed 0; unopened: 0x008CFF60 (below) |

Also in the dry run (no move): 0x0074E240 stays split_unknown with 2 spellings (its own self, lane C's record, is unchanged); 0x007F7600 stays agree_pdb.

## Header claims
- `rebuild/include/engine/CTCActivationReceptorBase.h` (55 includers): new guard `FABLE_RETAIL_CTCACTIVATIONRECEPTORBASE_ONSERIALISE`, inside the
  `FABLE_RETAIL_ACTIVATION_RECEPTOR_FRAME_PASS32` branch (the one that derives from engine/CTCBase.h). It declares
  `protected: virtual void OnSerialise(CPersistContext&, bool);`, the override of CTCBase slot 1 (F1-H1: no new slot; Ego_r 0x007EF670 /
  FableWin 0x02637DC0 `?OnSerialise@CTCActivationReceptorBase@@MAEXAAVCPersistContext@@_N@Z`; retail slot 1 of 0x01271F7C and of the Door /
  Relay / Chest tables is 0x007F77C0). Default off; only 0x007F77C0 defines it. Step 4b: every other includer unchanged.
- `rebuild/include/engine/CTCContainer.h` (4 includers + CTCContainerRewardHero.h): new guard `FABLE_RETAIL_CTCCONTAINER_ONSERIALISE`, the same
  declaration for CTCContainer (CTCBase slot 1 override; Ego_r 0x00913010 / FableWin 0x02AE5910; retail slot 1 of 0x012693AC is 0x008ED2B0).
  Claim granted by the coordinator for this round. Default off; only 0x0074E240 defines it. Step 4b: every other includer unchanged.
- The static-assert lines of both headers are already `FABLE_STATIC_ASSERT_AT`-pinned, so the added lines do not rename them.

### vftable emitters (F1-H1)
- CTCActivationReceptorBase 0x01271F7C: the landed emitter is 0x007F7710 (the constructor, on its own local model). It is carried as an owner,
  unchanged except for its completed `// Leaf:` line; vtgate2 reads as at HEAD. The opt-in cannot reach its local model.
- CTCContainer 0x012693AC: no landed row stores or emits `??_7CTCContainer@@6B@` (no reloc_bindings line; 0x0074FDE0, the ??_G, stores no
  vftable by design). There is no emitter to carry; the kit changes no vftable-emitting object.
