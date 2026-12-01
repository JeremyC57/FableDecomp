# Naming-queue plan: the whole queue, to the end (2026-11-29; plan sections replaced by PLAN2 on 2026-11-30)

Owner request (2026-11-29): "have the advisor make a full comprehensive plan for the naming queue", then "a plan for all the work in the
queue, not just the next couple steps".
- **Authorship:** the advisor's plan (framed as an expert game reverse engineer), written up by the coordinator.
- **Counts:** the tracker after landing nf497 (`453dafb731`, `rebuild/candidates/manual/naming/status/SUMMARY.md`); package sizes
  measured by NF498 (Phase 0).

## 1. Where the queue stands

| Status | Addresses | End state it needs |
|---|---:|---|
| agree_pdb | 31,478 | done |
| agree_std | 5,072 | done |
| agree_descriptive | 2,024 | done for now (a registered best guess); re-opened only by a new source |
| agree_unverified | 4,029 | triage: a PDB name under other letters, Ego_d, the SDK, FSE, Anniversary RTTI; else register |
| standin | 8,590 | open |
| split_fixable | 4,275 | open, target known |
| split_unknown | 6,191 | open, no PDB name |
| rtti_identified | 2,302 | retail RTTI names it; the code does not emit the name yet |
| rtti_conflict | 98 | identity |
| split_pdb_multi | 43 | ruling |
| unmeasured | 102 | landed rows with no usable Leaf line |
| **total** | **64,204** | done 56.93%; named incl. best guess 60.08% |

- **By tier:** T1 1,702 (callers only), T2 27 (letters only), T3 19,727 (units), in 7,624 class batches. That is under three addresses
  per batch: the head of the queue is families, the tail is many small classes.
- **Open:** 21,499 addresses, plus the 4,029 unverified and the 102 unmeasured.

**What the plan has to beat.**
- The seven agent passes landed on 2026-11-29 moved agree_pdb by 55.
- The scripted routes (nf490 / nf491) closed about 80 addresses per pass.
- At 80 per pass, the queue takes about 270 passes.
- So the first effort goes into generators that close whole families. Hand units are kept for cases that unblock many addresses.

## 2. End states
Every open address ends in exactly one of these:
1. **Proven:** agree_pdb or agree_std (two sources, the exact PDB / std spelling).
2. **Registered:** one spelling at every caller and at the self, listed in `rebuild/oracles/descriptive_names.tsv` with its basis (owner
   rule 2026-11-25). A split with no PDB name closes here by unifying its callers on the best-evidence spelling. That needs no identity
   proof.
3. **Research hold:** a recorded reason in one file, `pending/<date>_research/HOLDS.tsv`. It gets no queue line, because a queue line
   reserves the row.

## 3. The plan from 2026-11-30: PLAN2
Sections 3 to 6 of the 2026-11-29 plan are replaced by PLAN2, `rebuild/candidates/manual/naming/plan2/PLAN.md`. Its README lists the
checks and rulings. In short:
- **Packages:** P0 to P14 and H partition the 21,087 open addresses (commit `0b668bb5c9`), with a selector in INVENTORY.tsv's
  `package` column.
- **Fastest first:**
  - P0 tracker rules (no row edit);
  - P1 HP30-screened pairs (NF526) and P2 port_onto_header candidates (NF527), at an 82% rate on slot-screened rows;
  - P3 fold proofs;
  - P4 respells on an included header;
  - P6 self respells;
  - P5a / P5b ports onto headers, with a header round every 6 to 8 naming rounds;
  - P7 vftable emitters (the hidden slot exposure) and P8 caller ports;
  - P10 to P12 STL and template instances;
  - P13 / P14 research, then register.
- **Agents:** two naming agents. From phase 2 they split by target-class header: below `CF`, and `CF` and above (RP-7). Header-lane
  items queue in `naming/HEADER_QUEUE.tsv` and run as one header round.
- **Scale, as arithmetic:** about 240 to 560 round-pairs to the end of the queue at today's 14 to 20 rows a round. The levers are a batch
  chain tool (T1), the header screen (T8), reduced gates for renames (R521-2; calibration 6 of 10) and RP-1.
- **End states for the 14,655 no-PDB addresses (estimates):** about 5,060 agree_std, 700 agree_pdb by derivation and 8,900 registered
  best guesses.
- **Kept from 2026-11-29:** sections 1, 2, 7 and 8; the rule that a PDB-target family never goes to a best guess; one research pass per
  address; the burn-down table below.

## 6. Burn-down (every landing; re-rank the packages every four round-pairs)

| Pass | Agent | Package | Addresses closed | Note |
|---|---|---|---:|---|
| 2026-11-29 | NF494 | 9 | 3 | + Codex 0x00A19430 |
| 2026-11-29 | NF495 | 9 / 1 | 6 | 23 rows |
| 2026-11-29 | NF496 | 9 / 10 | 5 | 6 rows |
| 2026-11-29 | HP1 / HP2 | header lane | 4 / 3 | 26 + 13 rows, 14 Codex rows |
| 2026-11-29 | HP3 | header lane | 8 | 16 rows |
| 2026-11-29 | NF497 | 9 / 3 | 5 | 8 rows; R496-3 pilot held |
| 2026-11-29 | NF498 | measure | 0 | Phase 0; 1 Leaf row (0x00C6BE60) |
| 2026-11-29 | tracker | 8 / 1 | 78 + 85 | R498 rules: 78 `_$E` done, unmeasured 102 -> 17 |
| 2026-11-29 | HP4 | header lane | 2 | 12 rows; 0 link duplicates |
| 2026-11-29 | NF499 | 9 / 1 | 42 | 9 T1 + 33 alloc rows; 30 held (R499-2) |
| 2026-11-29 | HP5 | header lane / 3 | 24 | 34 rows; 22 CScriptThing slots by generator |
| 2026-11-29 | tracker | 3 | 46 | R500-4: PDB `??_E` counts as `??_G` |
| 2026-11-29 | NF500 | 3 / 9 | 34 | 4 vtunit classes, 30 alloc rows |
| 2026-11-29 | HP6 | 3 / 9 | 17 | 15 generator rows, CSurface duplicates; generator exhausted at 15 of 855 |
| 2026-11-29 | tracker | 11 / 8 | 1 + 28 | R501-3 fold list (0x00A01C10), R501-1 datum sidecar |
| 2026-11-29 | NF501 table lines | - | -42 | 79 witnessed lines surface 42 hidden splits (17 agree_pdb) |
| 2026-11-29 | HP7 | 3 / 9 | 38 + 4 narrowed | 74 rows; port pilot 12%, ceiling ~30 of 252 |
| 2026-11-29 | NF502 | 9 | 8 | scope route pilot 9 of 19 gated (8 land, 1 held); the route is not briefed again |
| 2026-11-29 | tracker | 8 | 15 + 2 | initializer anchor (R502-4), chain rule (R502-5) |
| 2026-11-29 | records | unverified | 120 to agree_descriptive | GameCODA SDK (74) and wchar_t `G` (46) best guesses |
| 2026-11-29 | HP8 | header lane / 3 | 14 + 3 narrowed | 41 headers compile alone with contract defaults; probe rows 0 -> 50 of 69; 16 rows |
| 2026-11-29 | NF503 | 8 / 9 | 9 + 20 | 5 thunk units (3 thunks, 3 initializers, 3 datums); scope route 20 of 34; fold tool 0 of 44 (spent) |
| 2026-11-29 | HP9 | header lane / 3 | 9 | pool ceiling 30 -> 53 of 252 with HP8's headers; header-alone work stops as a stream (RHP9-1) |
| 2026-11-29 | NF504 | 8 / 9 / 12 | 12 - 1 | thunk binders (d1 +6), CParticleEmitter scope (+4), CheckForRod identity (+2); 0x013CA818 surfaced (-1); access route spent (0 of 64) |
| 2026-11-29 | HP10 | header lane / 3 | 4 + 2 descriptive | override list on CEngineLandscapeRenderer (probe vftable proof), the two RHP9-2 headers, Swizzle twins by object order; base lists already in the tree (RHP10-1); gen_port item 3 spent |
| 2026-11-29 | witness pass | table | -25 agree_pdb (77 to splits) | 139 lines over 4,092 predicted rows; hit rate 9.8% v 39% predicted, so the pass stops (not extended to the pool) |
| 2026-11-29 | NF505 | 8 / 9 / 12 | 98 (46 letters, 15 thunks, 3 datum unit, 4 table, 2 scope, 1 rename proof) | virtual-letter route 92% on its pilot, scaling (NF506); thunk rule anch_th landed |
| 2026-11-29 | HP11 | header lane / 3 | 28 | derived-class override lists by script (3 headers, all slots retail); CGST pilot 27 of 38 (3 held R502-2, 8 out of shape); MsgIsHitBy unit closes 0x004AAB30 |
| 2026-11-29 | NF506 | 8 / 9 / 12 | 76 (84 letters - 12 pk holds + 3 datum unit + 1 thin - 3 table splits + 3 table) | letter route 94% at scale; R502-2 retro-check held 12 of 133 letter rows; tp datum binders by unit |
| 2026-11-29 | HP12 | header lane / 3 | 6 + 1 narrowed | 5 CGST out-of-shape rows, CSurface operator= Option S unit, CEngineLandscapeRenderer::Render; MiniMap and CCombatSequenceDef blocked on headers (HP13) |
| 2026-11-29 | NF507 | 8 / 9 / 12 | 9 (Q1 3, V5 2, P3 4) | Q -> U caller units incl. a two-self unit (R507-1); class census too slow (9,429 rows), grouped census R507-3; destructor letters are class units (R507-2) |
| 2026-11-29 | HP13 | header lane / 3 | 14 (+0 header commit) | engine/CCombatSequenceDef.h generated + 7 local-model rows; CCSG 7, MiniMap 4, 0x0082CD00 closes 0x009F2E70 + Swizzle twins, celr definers; items 3-4 to HP14 |
| 2026-11-29 | HP14 | header lane / 3 | 9 | CTCPhysicsBase flat-view slot list (body change, equiv 0 of 782); 4 V3_hold letters + 0x00724010; MiniMap unit 3 (4 of 11, stop rule); GetScriptThing route held (R502-2 stand-in copy, component-map collisions) |
| 2026-11-29 | NF508 | 8 / 9 / 12 | 2 | sound-list census R508-2 (9,429 -> 293 rows, control exact); tavern Q -> U unit + CModeStrafe letter; CDriveManager datum reader (0, rewitness); destructor pilot holds on D-e (Option S, R508-4) |
| 2026-11-29 | HP15 | header lane / 3 | 8 | last 4 CCombatSequenceDef local models ported (debt line closed); IS_THING_ALIVE copies EQ (2); MiniMap unit 4 (5); 0x007232E0 direct base call; GetSubDef family needs route 2 (HP16 pilot) |
| 2026-11-29 | NF509 | 8 / 9 / 12 | 2 (+2 thin) | 0x00B751F0 resize copy EQ + 0x00B7F3B0 thin row; CLoadingMemoryFailureHandler dtor Option S unit; 0 CTCPhysicsBase letters left; vorbis_ftoi lsp.c side stays external (R509-1); one-set audit to the owner |
| 2026-11-29 | HP16 | header lane / 3 | 3 | 0x00724010 qualified base OnCreate closes 0x006B0780; MiniMap unit 2 (0x00437930 closes, 0x00437800 narrows); GetSubDef route-2 pilot holds on an unsigned loop bound (one retry, RHP16-3) |
| 2026-11-29 | NF510 | 8 / 9 / 12 | 1 (+0 narrowing x2) | P5 datum binders (0x013CAA28 3 -> 2); C3 ctor joins the dtor unit (retail ??_7); F3V vorbisfile vorbis_ftoi static + thin row; s_unit_check extern "C" block read |
| 2026-11-29 | HP17 | header lane / 3 | 1 (+4 rows no move) | GetSubDef pilot lands (0x007086F0 closes); NPlayerGui_CDrawStatUpdates.h + 3 rows; TransferIn held on shared-header debt (RHP17-2, HP18) |
| 2026-11-30 | NF511 | 8 / 9 / 12 | 0 (6 rows landed) | 0x0049E740 datum read; lsp.c vorbis_ftoi Option S unit (4 thin rows, driver retired); destructor census: no no-header class, destructor letters move to the header lane |
| 2026-11-30 | HP18 | header lane / 3 | 3 (+1 narrowing) | TransferIn<float> on shared headers with the owner respell (3 close); CDrawStatUpdates 0x00439070 + 0x0064DD4D slot; AddRenownChange narrows (binder held, RHP18-4); CCreatureDef owner waits on 34 NEQ copies |
| 2026-11-30 | NF512 | 8 / 9 / 12 | 1 | 0x00CA3EF0 lsp.c thin row; 0x0049E740 respelled to CWorld (scoped census R512-1); 0x00693EF0 identity: ~CCreatureActionBase, not a fold (header-lane family) |
| 2026-11-30 | HP19 | header lane / 3 | 2 | 0x00686240 TransferIn copy pick-any EQ (nf420); 0x0057D8BE LowerBound EQ closes 0x00437920; CDrawStatUpdates dtor pair; 0x0043B570 waits on 11 sibling drawers |
| 2026-11-30 | NF513 | 8 / 9 / 12 | 0 (+1 narrowing) | GetAirResistance QAE -> QBE with two binders (0x00724010 to HP21); CCreatureAction family census; r449d mapping would hold 10 of 68 |
| 2026-11-30 | HP20 | header lane / 3 | 2 | Stamina + STC dtor pairs on CDrawBase retail branch; 0x0056FAD7 LowerBound EQ; DRAWERS.tsv 11-drawer table; 0x00444050 DeleteData copy NEQ (HP21) |
| 2026-11-30 | NF514 | 8 / 9 / 12 | 5 (+1 narrowing) | CCreatureActionBase slots SetHitDirection / SetHitPosition / GetActionStartRunningTimeSeconds / UpdateActionRunningTime (+ binder 0x008579D0); 0x004437C0 DeleteData<CDrawStatUpdates> (R514-1); AddToRenderList identity table |
| 2026-11-30 | HP21 | header lane / 3 | 3 | GetAirResistance opt-in (0x006AFDE0 closes); CDrawHealth pair + 0x00444050 copy EQ; CDrawPerceivers pair on a new header (+2 identical rows) |
| 2026-11-30 | NF515 | 8 / 9 / 12 | 11 (net, after the R495-2 split) | drawer DeleteData/Reset rows (0x004437C0, 0x00442190 close); CCreatureActionBase rest (+0x006627F0); F514-1 letters + 0x0056FAD7; 0x008C74F0 held |
| 2026-11-30 | HP22 | header lane / 3 | 5 (net, after the R495-2 split) | CDraw2DText pair on a new header (+DeleteData, ClearPrimitivesIfNecessary); CDrawQuickAccessIcons pair; F514-5 mapping proven (port to HP23) |
| 2026-11-30 | NF516 | 8 / 9 / 12 | 3 (+1 narrowing) | Health/Perceivers DeleteData + Reset; 0x00644644 ClearEffects duplicate closed; 0x00856240 PDB self; 0x008C74F0 held (route b) |
| 2026-11-30 | HP23 | header lane / 3 | 3 (net, after two R495-2 splits) | CTCPhysicsStandard force helpers (F514-5); AbilityButtons + GuildSeal pairs on implicit-dtor opt-ins; row-local ~deque declaration (RHP23-2) |
| 2026-11-30 | NF517 | 8 / 9 / 12 | 9 | 0x008C74F0 GetTrollBattle copy EQ (route b) + Option S letters (RHP18-4 lifted, R517-1 debt); CDraw2DText ctor on its header; 2DText / QAI DeleteData + Reset |
| 2026-11-30 | HP24 | header lane / 3 | 3 (net, after the R495-2 repairs) | CDrawMeleeActionButtonEffects pair (HP24 opt-in); MiniMap pair on CDrawMiniMap.h _TYPED_PASS26 (RHP24-2), 0x00442610 closes; `??_7` census partial (1,200 rows) |
| 2026-11-30 | NF518 | 8 / 9 / 12 | 6 (+1 agree_std, +1 narrowing) | AbilityButtons / GuildSeal DeleteData + Reset (both drawer `??1` close); 0x00440770 std self (R518-1 / R518-2); 0x00655B4E agree_std; 0x0043E420 Option S thin row of 0x00438230 |
| 2026-11-30 | HP25 | header lane / 3 | 1 (net 0 after the R495-2 split) | 0x0043B570 on all twelve drawer headers (VSLOTS, COUNTREF dropped; 13 DEBT lines and HOLDS 68 close); QuestInfo pair; slot-derive pilot (count only, RHP25-5) |
| 2026-11-30 | NF519 | 8 / 9 / 12 | 3 | Melee / MiniMap DeleteData + Reset (0x00443CF0 split closes, T3 nf334 / 0x004420D0 closes); 0x006541D1 on the 2DText header (0x00440770 4 -> 3 spellings); item 2 moved to HP26 |
| 2026-11-30 | HP26 | header lane / 3 | 3 | witness501 slot reader (adopted as witness501s.py); MiniMap overrides + ctor 0x0064E83F (v00 hand line goes, T3 nf378 / nf303 close); Damage / HTC probed (EQ 76), port to HP27 |
| 2026-11-30 | HP27 | header lane / 3 | 0 (copy-equality) | Damage / HTC drawers in 0x0043B570 on their headers (DeleteData / ??_G / dtor copies EQ); stat-bar copies held (RHP27-1, naming lane first); bulk slot derive 2,400 of 3,551 (SLOT_SELF_SAME 1,842 to apply, RHP27-3; SLOT_OTHER sandbox 31,996 -> 30,477) |
| 2026-11-30 | NF520 | 8 / 9 / 12 | 8 | QuestInfo DeleteData / Reset 0x00445370 / 0x00445470 (0x00443D70 split closes); five same_scope slot respells on row-local models (R520-2); 0x00477288 held (port_onto_header); ctor 0x0064F659 to HP28 (R520-1); 63 same_scope pairs in SLOT_QUEUE.tsv |
| 2026-11-30 | NF521 | recipe T1 | 0 | recipe round 1: lines 1-50 gave 0 respells (11 held, 40 not rename-only); yield stop on batch 1; T1 retired as a file-order recipe (R521-2), kept as a census; Xfer_ count: 14 rows / 14 stand-ins, three groups |
| 2026-11-30 | HP28 | header lane / 3 | 6 (+2 agree_std) | QuestInfo ctor + list-base ctor (0x0064F659 / 0x00655B33, GuiMode opt-in RHP28-4); Def slot selves 0x00431E30 / 0x0046C294; Damage / HTC ctors (0x0064D3DA + 0x00655B18, 0x006542A4); singleton and CTCHaste opt-ins for NF524; 1,283 pdb_name slot pairs classified (SLOT_PDB_CLASSES) |
| 2026-11-30 | NF523 | 8 / 9 / 12 | 4 (+1 agree_std) | stat-bar list selves 0x004407B0 / 0x0043FD40 / 0x0043FD80; DeleteData / Reset for CMultiStatBar / CAutoPickupBar; new NPlayerGui_CAutoPickupBar.h + implicit-dtor opt-ins (includer proof by the coordinator, R523-2); 11 self-target verdicts |
| 2026-11-30 | HP29 | header lane / 3 | 18 | 15 CIntelligentPointer ??_G rows (header already emits them; label was a heuristic miss); Def GetSizeofClass 0x0045853A / 0x00677350; 0x0082A460 on CFadeInFadeOutBase inline-ctor opt-in; 0x00BE8920 virtual CTemporaryBuffer dtor (landed by hand, DIFFER both sides; 0x00A98910 split closes) |
| 2026-11-30 | HP30 | header lane / 3 | 5 | stat-bar binders 0x00443190..0x00443CA0 + four 0x0043B570 copies EQ (CCrimeStatBar implicit-dtor opt-in); header_lane screen: yes 56 / opt-in 161 -> naming, no 12 + 10 hand-read -> HEADER_QUEUE |
| 2026-11-30 | NF526 | P1 (HP30 screen) | 8 | five Def ??_G (yes pairs 5 of 41: 14 abstract, 15 no vftable emission, 3 leaf differs, 3 held, 1 false) + three stat-bar binders; NF526-1..3 |
| 2026-11-30 | NF528 | P1 (opt-in pairs) | 16 | 0x004784E4 Transfer + 15 ??_G harness rows (15 of 161 opt-in pairs; pool exhausted); NF528-1..3 |
| 2026-11-30 | NF530 | naming (slot-named respells) | 5 | 4 slot-named selves + 0x00458C66; screen 32 targets -> 12 pass; copy-harness item 0 of 17; NF530-1..7 |
| 2026-11-30 | NF529 | naming (carried rows + ??_E / ??_G pool) | 19 | NCameraModes / CGenericVar ??_G (I1), 0x008571A0 slot-8 self (I2), 15 ??_G header ports (destructor pool 15 of 93, exhausted: 38 wait on P7, 9 strong-duplicate ctors, 3 fold proofs); 0x007650D0 pulled at landing (header defines its base); NF529-1..3 |
| 2026-11-30 | NF531 | naming (P6 / P4, klass >= CF) | 14 | 4 slot-named selves (CResource x2, CMeleeCombatAbilityDef, CAbilityTrackLevelDef), 9 script-base slot forwarders (P6a, 9 of 9), CTexture::Unlock; P4 `_Methods` 0 of 16 (to P5a); NF531-1..3 |
| 2026-11-30 | NF532 | naming (NF529 neighbours, P3 sample, P6 below CF) | 8 | five CGenericVar Init slot selves + three CCreatureAction ctors; P3 0 of 5 (leaves the lane); ctor family 3 of 53; 0x0056E2F0 and unit 00764f70 held at landing (NF532-3 / NF532-4) |
| 2026-11-30 | NF533 | naming (P6 / P4, klass >= CF) | 22 | nine CPlayer mode handlers + nine CThingFilter operators + four single-member ports; the easy families at CF and above are used up (452 screened, 363 passed, 22 gated); NF533-1..4 |
| 2026-11-30 | NF534 | naming (held units, P6 below CF) | 8 | the CCameraPointModeBase unit (0x0056E2D0 drops a size pragma: NF534-1) and the NShape::CTrack unit, both held by NF532, plus 2 P6 retypes; screen 80 of 214 pass, 2 of 4 probes ported |
| 2026-11-30 | NF535 | naming (explicit list, CF and above) | 39 (30 moves) | 15 filter retypes, three RHP5-9 EQ owner units, six GetBoundingInfo callers, ten PDB renames (10 of 10 probed); NF535-1..5 |
| 2026-11-30 | NF536 | naming (explicit list, below CF) | 12 | two header ports + ten respells under NF533-1; 3 pulled at landing (resize definer, local enum); R1 and the camera ctors held (NF536-1: ctor ports gain base ??_G copies; P7 design item) |
| 2026-11-30 | NF537 | naming (explicit list, CF and above) | 15 | 22 rows: the OverlappingArea unit (0x0050EF30 + four emitters), eleven R3 respells, six S4 singles; 0x00744FB0 filter unit to the header lane (F537-1), 0x00809210 to a design item (NF537-1) |
| 2026-11-30 | NF538 | naming (explicit list, below CF) | 15 | 18 rows: R1 with its inline ~CShape, the 0x00B2AE60 and 0x00AA7950 units (owner copies demoted), ClearPrimitiveHandles over a registered guess, P6 singles; 0x00B59C70 under HP31-1 |
| 2026-11-30 | NF540 | naming (explicit list, below CF) | 8 | 12 rows: 0x007634E0 inline ~CShape, the 0x00550A70 ctor unit (pick-any with its owner, NF540-3), nine P4 respells; U2 held (NF540-2), 0x00B50C80 unit to the header lane (NF540-4), 0x009B05F0 pulled after a pk stop (R502-2) |
| 2026-11-30 | NF539 | naming (explicit list, CF and above) | 27 | 34 rows: twelve registered guesses take their PDB names (second source: slot, string, call target or the NF539-1 elimination test), the CTestQuestNameCompare unit, AddResource binders, P6 singles; three units pulled under NF539-1 |
| 2026-11-30 | NF542 | naming (CF and above, screen first) | 14 | 20 rows: NF539-1's three units by PDB-build call targets (0x00449CB0 is UpgradePlayerToMainPlayer), three strong-owner ctor units, IsAngry, seven screened singles; screen: 275 rows, 233 header-test passes |
| 2026-11-30 | NF541 | naming (below CF, screen first) | 23 | 27 rows: the particle-emitter resize unit (U2 since NF536), 0x00BB6B50 own respell, 0x005502E0 plain inline, 21 P6 rows + a thin row; screen 44 passes, 21 of 23 probes ported |
| 2026-11-30 | NF543 | naming (CF and above, from NF542 screen) | 23 | 24 rows: 15 screened singles, the SetLastActionHandedness unit, 7 item-2 rows; 0x00449B40 is RemovePlayerCharacter (held for header declarations) |
| 2026-11-30 | NF544 | naming (below CF, screen + P5a) | 10 | 21 rows: the GetTimeToBlendIn unit (12 rows), TestDirForValidFilePermissions, three CActionEvent ctors (NF544-1), four chunk rows; P5a screen below CF: 963 after exclusions, 269 header-new passes |
| 2026-11-30 | NF545 | naming (CF and above, P5a class moves) | 16 | 15 class moves from NF542's screen (seven CPlayer mode handlers, CTCPhysicsBase, CTCHeroExperience, CTCPerceiveThing, CTCHeroRangedAttacks), SetStateAfterTime (NF531-1 / -2); NF545-1 / NF545-2; F543-4 held |
| 2026-11-30 | NF546 | naming (below CF, P5a from NF544's screen) | 30 | 13 Clone + 9 GetName virtuals (46 own-vftable slot pairs, NF546-1), PeekName x4, IsOpen, IsUsingAnimationMovement, OnAnimationLoaded x2; 12 probed rows held / to the header lane (F546-1..8); 199 screen passes unprobed |
| 2026-11-30 | NF547 | naming (CF and above: NF545 leads, 0x009BA170) | 14 | 15 rows: ReadAsStringUntilWholeString (NF545-1), the CTCPerceiveThing sight setters with OnCreate (NF547-2), seven CRenderManagerCore draws, CalculateRadius, UpdateLargestFreeArea, two self-only; CHandleBasedMemoryPool unit to NF549 as Option S (NF547-1) |
| 2026-11-30 | NF548 | naming (below CF: F544-13, table-bound class moves) | 9 | 15 rows: the two GetChunkInfo units with four vftable emitters (two thin includers regraded by hand), nine class-move accessors whose PDB spelling a landed caller already binds; 0x004A9210 held (NF532-3); 49 more of that family unprobed |
| 2026-11-30 | NF550 | naming (below CF: F548-1, F544, the fade unit) | 5 | 8 rows: 0x00439070 + 0x004A9210 (IsScreenFullyFadedOut), six table-bound class moves (WriteUBYTE pick-any, NF550-1); 8 < 15 on the F548-1 family only (the 33 rows without a verdict go to NF552; NF548's full screen still had 717, see NF554). F548-1: 19 of 49 looked at, 30 unvisited (00644424 .. 00970760 in pending/2026-11-30_nf548_handback FOLLOWUPS F548-1, minus NF550's); F544-1..6 / 8..11 to HOLDS |
| 2026-11-30 | NF549 | naming (CF and above: Option S unit, F547-2, CSurface) | 11 | 15 rows: the CHandleBasedMemoryPool thin rows on their unchanged owner (Option S), SetSound / SetSmellRadius (U1 form), four CSurface and two CTexture class moves (0x009F2F60 strong, NF549-2), three single class moves; 0x00A02C00 held (NF549-1) |
| 2026-11-30 | NF552 | naming (below CF: F548-1 rest, binder respells, F549-3) | 8 | 14 rows: nine binder respells close 0x004A9210 / 0x00993E50 / 0x004349D0, three class moves close 0x00985420 / 0x0084CF40 / 0x00435000 and 0x009852C0 / 0x00639E40, F549-3; F548-1 family done (33 of 33 verdicts; below CF NOT exhausted: 717 screen rows go to NF554; ??0 / ??1 rows: 006f8aa0 header lane and the 16 no_time ctor / dtor rows are design-item work, R523-1) |
| 2026-11-30 | NF551 | naming (CF and above: the 185-row open-screen pool) | 18 | 18 type_model rows (six CPlayer, CTattooDef, P3..P7); verdicts 188: ported 18, header_lane 34, held 23, no_time 113 (to NF553); 30 ??0 / ??1 rows of NF551 / NF552 excluded for the base-dtor design item |
| 2026-11-30 | NF553 | naming (no_time rows of NF551 / NF552) | 8 | 8 rows: five rename-level respells (closing 0x00AEAB00 / 0x00AF28C0 too), SetLeftStickLookAround (elimination + field order), two Start -> Open binders; 16 probed, 91 no_time (41 to NF555, 35 next, 16 virtual class moves held for the NF553-1 slot-label control) |
| 2026-11-30 | NF554 | naming (below CF: NF548's screen pool) | 7 | 7 rows (GetThemeWeight by NF542-2, GetAttackerProng const, two level-script rows, GetEntryDataType pick-any); 644 held by the coordinator's "control first" message, re-binned: 430 deleting dtors, 121 slot-named, 71 nodecl, 22 manual (the "717" counted 430 deleting dtors) |
| 2026-11-30 | NF553-1 control | coordinator | - | ret N vs label parameter bytes: CGSI 907 / 907, the held rows' 159 classes 965 / 965, 0 mismatches; NF554-1 releases rows whose own ret N matches; the three rtti_conflict rows are NAME_FIXES |
| 2026-11-30 | NF555 | naming (F553-1 + NF553 retype rows) | 9 | 8 rows (Open binder, 2 row-local retypes, 5 header ports) + 2 callees; probed 20 of 41; 10 type-model rows to HOLDS (third agent), 11 virtual class moves wait for a pilot |
| 2026-11-30 | NF557 | naming (CGSI NAME_FIXES, pilot, slot-named engine rows) | 18 | 17 rows: 3 NAME_FIXES + 14 slot-named (19 ported, 2 pulled at landing on NF532-4); pilot 0x008A03F0 held with a needs list (F557-6) |
| 2026-11-30 | NF556 | naming (NF553 retype rows, split_fixable, CBankFile) | 25 | 22 rows + owner edit; 0x0071DE20 pulled (NF532-4); 14 held, 12 header lane |
| 2026-11-30 | NF558 | naming (CGSI thunk NAME_FIXES, two pilots) | 5 | 10 rows landed (7 name fixes, 1 row-local respell, 2 virtual-class-move pilots); 10 header lane |
| 2026-11-30 | NF559 | naming (R499-2 reopened, push_back reissues, slot-named AI / combat rows) | 22 | 15 rows ported (12 slot-named, 0x0055AC90, 0x00958C00 narrowed, 0x0084D8B0); 6 held (three push_back on NF559-1, 0x0057AE53, 0x00724240, 0x009A6610), 1 header lane |
| 2026-12-01 | NF560 | naming (CGSI family on NF558 B3's recipe, 0x00637DA0, slot-named rows) | 22 | 7 rows ported + owner edit (3 CGSI class moves, 3 engine slot rows, 0x00637DA0); 13 header lane (F560-1..5, F560-8), 2 held (F560-6 / F560-7 to NF562) |
| 2026-12-01 | NF561 | naming (F559-4/7/8/9 follow-ups, CAIStateGroup slot rows) | 22 | 14 rows landed (9 slot rows, 0x0055B880 / 0x00661AA0 selves, the 0x00724240 std:: unit); 2 pulled at landing (NF561-2 / -3), 5 held, 1 header lane |
| 2026-12-01 | NF562 | naming (F560 / F559 follow-ups, push_back probe, 12 slot rows) | 22 | 11 rows landed; 2 pulled at landing (NF562-5 / -6, to NF564), 3 held, 5 header lane (HP33), 1 not_naming |
| running | NF563 / NF564 / HP33 | naming x2 + header round | - | NF563: RN561-1 same-TU probes, F561-8, 17 slot rows. NF564: 15-row reissue units (0x00960760, CDiskFileWin32 unit, 0x0067CDB0, F561-4 / -5, 0x008A9020, 0x0048D400 + 0x00501450). HP33: HEADER_QUEUE largest first (F560-1 first) |
| next | naming | slot-named pool | - | NF553's 15 released virtual class moves + NF554's 120 released slot-named rows (each with its own ret N match), the three CGSI NAME_FIXES |
| 2026-11-30 | NF525 | naming / 3 | 9 | I2 + I3 (NF524) and P1 (port_onto_header calibration, 4 of 4); PORT_SCREEN: 532 pairs -> 322 candidates, 118 T3, 64 inherited_slot; R525-1..3 |
| 2026-11-30 | NF527 | P2 (port_onto_header) | 19 | 16 Transferable* slot selves (16 of 28), 0x004B6AA0 / 0x009A6B70 singleton twins, 0x0043B570 opt-in; R527-1..3 |
| 2026-11-30 | HP31 | header round | 11 | six header opt-ins; 11 of 11 attempted overrides (CTCDoor, CTCStockItem, CMap, CMenuEntry, CFrontEndButton, CTCGuard); HP31-1 / HP31-2 |
| 2026-11-30 | NF524 | 8 / 9 / 12 | - | I1 14 port_onto_header rows gated (to land; 7 ALL_EQ, 7 by R524-1); I2 / I3 partly gated (NF525 finishes); 0x00548790 needs 14 accessors; 0x0052EEC0 held |
| rule | agents | - | - | owner 2026-11-30: back to two agents (one naming, one header) when the next of NF522 / NF523 / HP28 finishes; that finisher is not replaced |
| 2026-11-30 | NF522 | 8 / 9 / 12 | 1 (+1 narrowing) | T1 census finished (955 needs_port lines under 361 headers; T1 yielded 3 rows over two rounds); T1 batch 0x00646010 / 0x00BDE860 / 0x008E6940 (rename-only, full gates; calibration 3 of 10); R522-1..8; not replaced (owner: back to two agents) |
| later | slot apply | tools | - | after the slot reader: SELF_SAME + alias pairs (0 NEW_SPLIT proof incl. alias-only targets), then group (a) / base-name pairs from a full witness pass with before / after in HANDOFF (pilot: -1,230); classify the 235 unassigned (b) pairs |

## 7. Outside the plan: the 28 Codex pass 31 rows still reserved
They are listed in `pending/2026-11-28_codex_pass31/RESERVED.tsv`, each with its gate:

0x00BD3070, 0x00500540, 0x00509A20, 0x00590F0B, 0x0099F570, 0x0099F600, 0x00DAADD0, 0x00DC93F0, 0x00DF5000, 0x00E20600, 0x00E93EB0,
0x00EF9280, 0x00F1EED0, 0x0078FD60, 0x00795300, 0x00C0B570, 0x00723E50, 0x00EE91E0, 0x005AC10E, 0x00502E90, 0x0087CFE0, 0x005F59C7,
0x00879900, 0x00A2F740, 0x00BAA870, 0x009A2000, 0x00C461E0, 0x00C72200.

**Also outside naming (byte-matching or link work):**
- **0x00BF8810** CLandscapeBackgroundTreeNode::UpdateStaticLOD: a landed row that has never matched. HP4 found four retail blocks the
  row lacks; its best source reaches equal length (912 B) but differs in register choice (`pending/2026-11-29_hp4_handback/`). It holds
  the 4-row bgtree_private unit.
- **The MakeOne scaffolding family:** 539 landed rows define a strong `?MakeOne@@YAPAXXZ` helper (test scaffolding, not a retail
  function), so any two in one link set duplicate. HP4 moved three into an anonymous namespace. The rest is a scripted Phase 6
  link-hygiene pass, not naming yield, and gets no T3 lines (a T3 line would reserve 539 rows).

## 8. Coordinator rules this plan relies on
- **Claim lines** are written without `0x` addresses, because land_scripted holds every address an open claim names.
- **Table lines:** land_scripted applies only TABLE_CHANGES.
  - A unit that respells its own binder needs that binder's table lines rewitnessed by hand (GOTCHAS 2026-11-29).
  - A batch's own hand table lines may surface splits on purpose (R495-2).
- **Scripts:** the coordinator scripts are in `tools/decomp_pipeline/linux_lane/lane_tools/coordinator/` (apply_records.py, trkcmp.py,
  cut_oracle.py).
