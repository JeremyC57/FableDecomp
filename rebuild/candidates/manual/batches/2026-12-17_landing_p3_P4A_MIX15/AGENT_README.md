# PLAN5 kit P4A_MIX15: agent A round-15 resume queue, 7 tracker moves (one mixed kit, coordinator ruling 4)

Staged and gated; nothing is landed. PLAN5 agent A, round 15. One mixed kit of three resume items, as the coordinator allowed (the P4A mix1
precedent): the items together come to 7 moves (at least 5 required), each changed header is named under "Header claims", and no two items touch
the same header. Every decision is in `DECISIONS.tsv` (`decisions_check.py --pending --rows`: all pass).

- Gated on origin tip 83b6afb47c (`logs/GATED_AT.txt`, `logs/land_check.log`). The last line is `KIT_P4A_MIX15_GATES_PASS`.
- **Queue subject:** `land: agent A resume queue, 6 PDB-hint selves onto their two-PDB virtual spellings and one RTTI deleting destructor made a thin row, 7 tracker moves (PLAN5 kit P4A_MIX15)`
- **Body:** `0x007F77C0 becomes CTCActivationReceptorBase::OnSerialise through a guarded F1-H1 opt-in in engine/CTCActivationReceptorBase.h; the CPSCSplineBase / CPSCSpline / CPSCSingleSprite WriteBinary trio (0x00B21630, 0x00B1AFF0, 0x00B06060) moves onto the const reference virtual; 0x008D4720 becomes an Option S thin row of 0x008D4740 (??_GCGameScriptThing); 0x008ED2B0 becomes protected virtual CTCContainer::OnSerialise, with binders 0x0074E240 and 0x00750010 ported onto engine/CTCContainer.h's opt-in FABLE_RETAIL_CTCCONTAINER_ONSERIALISE (option a). 7 reloc_bindings lines (4 replace, 3 add). 1 T3 line (0x006AF700).`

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

Also in the dry run (no move): 0x0074E240 stays split_unknown with 2 spellings (its own self, lane C's record, is unchanged); 0x007F7600 stays agree_pdb; 0x00750010 stays agree_descriptive (self unchanged).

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

## Rows and owners (11; every one compiled against HEAD)
| address | row | change | proof |
|---|---|---|---|
| 0x007F77C0 | CATBanditAlly_OnPersist_007f77c0.cpp | self -> `?OnSerialise@CTCActivationReceptorBase@@MAEXAAVCPersistContext@@_N@Z` on the header opt-in | bytes EQ 70 |
| 0x007F7600 | CTCActivationReceptorCreatureGenerator_OnSerialise_007f7600.cpp | owner: base call binds the MAE spelling | EQ 76, callee relocation only |
| 0x007F7710 | CTCActivationReceptorBase_CTCActivationReceptorBase_007f7710.cpp | owner (vftable emitter): `// Leaf:` line completed only | object unchanged |
| 0x00B21630 | NParticleEngineCPSCSplineBase_WriteBinary_00b21630.cpp | self -> `UBEXAAV` (const reference virtual) | EQ 185 |
| 0x00B1AFF0 | NParticleEngineCPSCSpline_WriteBinary_00b1aff0.cpp | self + base call onto `UBEXAAV` | EQ 58 |
| 0x00B06060 | NParticleEngineCPSCSingleSprite_WriteBinary_00b06060.cpp | self + base call onto `UBEXAAV` | EQ 576 |
| 0x008D4720 | (thin) includes 0x008D4740's source | Option S thin row, `??_GCGameScriptThing@@UAEPAXI@Z` | EQ 30 |
| 0x008D4740 | CGameScriptThing_CGameScriptThing_008d4740.cpp | parent, unchanged text; its dtor stand-in binder is gone | relocation rename |
| 0x008ED2B0 | CTCContainer_OnSerialise_008ed2b0.cpp | self -> `?OnSerialise@CTCContainer@@MAEXAAVCPersistContext@@_N@Z` | EQ 183 |
| 0x0074E240 | CTCContainerRewardHero_Persist_0074e240.cpp | owner: base on engine/CTCContainer.h, callee respelt; self unchanged (lane C) | EQ 58 |
| 0x00750010 | CTCChest_Persist_00750010.cpp | owner: the second binder of 0x008ED2B0 (found by step 3b, unrecorded at HEAD), ported as 0x0074E240; self unchanged | LEAFEQ 50 |

Step 3b residual census: `RESIDUAL_OK.tsv` has 8 lines. Each hit is either the same function under the kit's new spelling seen in a
standalone test or a comment, or (for the old `?OnPersist@CAT_BanditAlly@@` self) another function, 0x00F0A8E0 NScript::CQ_AmbushTradersScript::CAT_BanditAlly::OnPersist.
`HDR_AS_HEAD.txt` lists the 9 rows whose shared-header warnings are as at HEAD (step 1e passes; no row gains a warning).

## R11b / R11c proofs (`R11B_PROOF.tsv`)
- 0x008ED2B0: base anchor 0x00686960 (CTCBase slot 1), PASS.
- 0x00B21630, 0x00B1AFF0, 0x00B06060: sibling anchor 0x00AFEE00 (CPSCRenderMesh::WriteBinary `UBEXAAV`), common base slot body
  0x00BFEA08 (`_purecall`), PASS.

## LEFT (coordinator rulings; not in this kit)
- **0x00857F30** goes to lane C. What agent A found: binder **0x0066A690** is an agreed row in no lane; the planned self respell was
  `??0CCombatActionBase@@QAE@PAVCThingCreatureBase@@PAVCThing@@JABVCSoundPair@@@Z` -> the PDB spelling of the CCombatActionBase constructor
  (Ego_r + FableWin), with 0x0066A690's call respelt in the same kit.
- **0x008CFF60** unopened: its constructor needs the scaffold constructor moved out of 0x008D4740 (LNK2005 risk); its T3 line plan4_P4A_F1B stays.
- **0x006AF700**: T3_ADD line (header claim on engine/CTCPhysicsBase.h, 2,103 includers; opt-in name
  `FABLE_RETAIL_CTCPHYSICSBASE_CONSTRUCTFROMPARAMS`; PDB `?ConstructFromParams@CTCPhysicsBase@@UAEXABVCTCParamsBase@@@Z`; binder 0x00723570 binds the pointer variant).

## T3 lines this kit resolves (strike candidates)
- plan4_P4A_C7H 0x007F77C0; plan4_P4A_R11B2 0x008ED2B0; plan4_P4A_R11B5 0x00B06060.

## Gate history
- g1 was stopped by the 30-minute background limit of the lane's shell during step 3d (not a gate failure).
- g2 stopped at 3b (residual census: the unrecorded binder 0x00750010, now in the kit, and the RESIDUAL_OK lines) after a shared orphan_cache race in 3d (fixed upstream by 6e44330157).
- g3 stopped at step 4 (strict headers: HDR_AS_HEAD.txt was empty; now lists the 9 rows).
- g4 stopped at step 6: the thin row 0x008D4720's object is the parent's translation unit, so it now defines ??_7CGameScriptThing@@6B@ with
  the parent's own verdict (identical to 0x008D4740's HEAD verdict). `VT_ACCEPT.tsv` records it with `logs/vt_008d4720.expected`, as kit K02 did for
  its thin rows.
- g5 is the gated run (`logs/land_check.log`).

Re-derived lane inputs this round (the round-14 copies were gone): `rtti.tsv` (copy of rtti-vtables-full.tsv, the bogus CTCBase slot 28
entry 0x00646E45 dropped by the proofs), the r12 method / intro tables from the TPI dumps, and the tracker dump `rec.json`.
