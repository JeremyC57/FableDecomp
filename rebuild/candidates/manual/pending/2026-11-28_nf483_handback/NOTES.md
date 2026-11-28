# NF483 notes (2026-11-28): CTCInventoryBase remainder + self-flip pool

## Reading (lean, per BRIEF.md)
BRIEF.md; BRIEF_NF_BATCH.md top section + rulings NF480 .. R482-5; input/NOTES.md (NF482); landed c1 README. GOTCHAS not read whole.

## Part B triage (tools/triage483.py -> slots483.py -> triagefin483.py; TRIAGE.tsv, work/triage_counts.tsv, work/triage_table.md)
Per row: class / method from the landed self; RTTI primary chain (rtti_bases.tsv, offset-0 bases only); where the model lives (row,
shared candidates include, engine header); for C and each primary base the engine header's `virtual ... M(` lines and their #if guards
(landed opt-in = #defined by a landed row source); the landed includer's define block (shortest) as witness; then the R482-2 slot check:
clang MS-ABI `-fdump-vtable-layouts` of `struct Z483 : X {}` under that define block, the method's slot v the pool's retail slot.
Counts (506): **a 326 / b 14 / c 33 / d 133**. Routes inside (a): B-stub-same 136, B-nobase 128, B-stub-renamed 23, A-own-header 20,
B-otherbase 12, B-MI 7. (d) includes: slot check not MATCH (NO_TABLE: clang error / no virtual dtor, 77 before the merge; MISMATCH 4:
CTCActionUseBase OnCreate retail 6 v header 4, CThingCreatureBase / CThingGameObject WorldUpdate 19 v 3; NOT_IN_TABLE 7), 33
A-own-header without a matching slot, 13 stay-off (NF481 rows / locks), 11 CMouseDX + 10 CMemoryAllocatorFixedSize models in shared
`include/candidates/*.h` (header change), 8 scalar deleting dtors (??_G: the flip makes the class polymorphic, R480-2), misc.
pdb_sets = one: 21 rows (flagged `pdb_sets=one(best-guess)` in TRIAGE column block_witness_flags).
(b) ??_7 / ??_G object check for the 14 (b) rows: NOT run (budget); they stay (b) = port-or-hold pending that check.
Known triage limits: header matching is by method name (the generator's object gate is the real check: new DEF == pool pdb_virtual).

## Generator (tools/port483.py: generalises port_inv482.py to any base header with a landed polymorphic opt-in)
Spec per row: derived leaf, stub (local stand-in base, `-` = none), qualified base, define block (blocks.json key or file).
Removes the stub, inserts the landed includer's define block (or, when the row already includes the base header without the opt-in,
only the #define lines before that include: shape R483-3), re-bases the derived model, re-qualifies `Stub::f(`, drops derived fields below
the base end (clang record layout of HEAD), pads to the first kept field (MI-safe: measured on the new TU), then requires clang layout
HEAD == new (every kept field offset, sizeof). Extra landed opt-ins for members the stub provided: tools/optin483.py (e.g.
FABLE_RETAIL_CTCBASE_COMPONENT / _WORLDSEED / _PEEKPLAYERMANAGER).
- CTCBase family (47 B-stub-same): 42 layout-equal (b1), 5 fail (UpdateTrap / Smash: no landed opt-in; 007b2ab0 ParentThing is a
  reference in the row's model; 007e00d0 CTCBase.h static assert; 0074f080 sizeof 0x19 -> 0x1C).
- other stub routes (106): 20 layout-equal (b2 = 18 after stay-off), the rest header-chain redefinitions (ETCInterfaceType, CWideString,
  CTCPhysicsBase, CDefPointeeBase ...) or missing members.

## Batches (ready: b1, b2; drafts / pilots moved to work/drafts/)
- b1 (CTCBase family, 42 gated): **30 ACCEPT**, 12 HOLD: 9 objgate NOT_EQ (0x00625ED0 / 0x007BA550 / 0x00800460 gain EH state .xdata$x
  from the polymorphic base; 0x0065B0B4 / 0x006CEFE0 / 0x0077CB60 / 0x00787550 / 0x007875D0 / 0x00787690 inline bodies change), 3 stay-off
  (named in T3_PORT_QUEUE.tsv as binders: 0x006E1620, 0x007498E0, 0x007E0750). Two rows (0x0065C781, 0x007C9920) carried a mangled
  `// Leaf:` naming the QAE self: respelled to UAE and regraded (work/drafts/b1L; evidence/b1L).
- b2 (other bases: CAIStateGroupBase 6, CEngineInternalPrimitiveBase 3, CDefClassBase 1, CMainGameComponent, CCreatureActionBase,
  CNavigatorBase; 18 gated): **13 ACCEPT**, 5 HOLD: 0x007D8140 (`.drectve` gains an /alternatename), 0x00BAD8A0 (objgate NOT_EQ, vland
  DIFFER), 0x004E077D / 0x004E1225 (pdb_sets = one: R482-2 needs both name sets), 0x00725E60 (its removed stand-in CTCPhysicsStandard
  is a REAL intermediate class: the port re-parented the row onto CTCPhysicsBase; not a stub swap).
- The NOT_EQ causes named above are INFERRED from objgate's section keys (ASSOC .xdata$x added; COMDAT data differs), not diagnosed.
- Gates per ACCEPT row: clang precheck HEAD / new / test (0x00706F40 and 0x0045F178 tests via D1 `cl /Zs`); vland HEAD v new at one
  path, same grade (RELOCATION_MATCH PASS); objgate ALL_EQ under exactly the self rename (no callee rename, no new COMDAT), `.drectve`
  equal; name_gate NO_WORSE; pk no new NEQ; /FORCE link 0 new unresolved, duplicates unchanged (b1 1 -> 1: the pre-existing
  GetSubDef<CCreatureDef> pair; b2 0 -> 0), planted duplicate control fires (evidence/link_control.txt); the new object DEFs the pool's
  pdb_virtual and no longer the QAE self (post483.py); R482-2 slot check MATCH (TRIAGE slot_check); self census NONE
  (evidence/selfcensus.txt over 127 / 159 compiled HEAD objects of every landed row naming class AND method; 3 census sources failed
  clang and were text-checked: method named only in comments / not called). Tests unchanged (each embeds its own copy of the body).
- Table: no change (no reloc_bindings line names any old self; no callee respelled). SELF_SYMBOLS.tsv per batch (46 lines).
- Tracker dry run (sandbox482, b1 + b2 as first finalized, 46 rows): agree_pdb 31,054 -> 31,100, T3 19,886 -> 19,871, no other address
  changed. Three rows were held after it (above); with no table change each row moves only its own address, so their three lines were
  dropped from the diff rather than re-running: **final effect 43 addresses, agree_pdb 31,054 -> 31,097 (+43), T3 19,886 -> 19,873**
  (30 agree_unverified -> agree_pdb, 13 rtti_identified T3 -> agree_pdb; evidence/TRACKER_EFFECT_final.tsv).
- Locks: LOCKS.txt = the 43 ACCEPT rows; the 17 held rows' locks released.
- Shape: land_scripted.py reads RESULTS.tsv (ACCEPT rows), rows/<a>.cpp and head/payload.json; held rows' sources sit in held/ (ignored)
  and rows_held.txt lists them; head payloads still carry every gated row (harmless: only ACCEPT rows are looked up).

## Generator coverage (port483.py)
Covers route B-stub-same and B-stub-renamed for any base whose engine header has a landed opt-in, incl. MI derived models and the
"header already included without the opt-in" shape; not yet B-nobase (R483-1), B-MI stubs with a stand-in secondary base, B-otherbase
(an intermediate stand-in), A-own-header. Success: CTCBase family 42 / 47 layout-equal -> 30 ACCEPT; other bases 20 / 106 layout-equal
-> 16 ACCEPT (most failures are header-chain redefinitions of the rows' own local models).

## Where to resume
1. Rulings R483-1..5. With R483-1 yes: B-nobase (128 rows) through port483 with stub `-` (pilot 3 first).
2. b1 / b2 NOT_EQ holds: check whether the EH-state rows want the header's non-virtual-dtor variant (none landed) -> likely port.
3. (b) rows: the ??_7 / ??_G object census (14 rows) was not run.
4. Part A: the base header pulls fable_string.h only under _VTABLE; the OnCreate rows may not need _VTABLE (only _ONCREATE), so
   0x005CD33F (local CCharString) may generate without it. Then chain-port the CTCBase-modelling rows (0x005F4A86, 0x00602E30, 0x005FCB10, 0x00602F30) by also dropping their local CTCBase
   model (needs the landed CTCBase opt-ins for GetThingManager / PeekWorld); then the 8 OnCreate callers as one batch.

## Part A (CTCInventoryBase remainder; work/partA_reasons.tsv -> STATUS.tsv part A)
All 15 opened and run through port483 (clang only, no VC7.1 grade): 5 PDef rows hold (private PDef + typed CDefPointer, header-chain
redefinitions, 006116e0 stand-in names = CaptureBackBufferToTexture / SetInventorySelectionState (NAME_FIXES.tsv)); 8 OnCreate: 5 generate
(3 layout-equal, 2 sizeof +4), 3 header-chain redefinitions -> all 8 held as one unit (R483-4); 2 _Map rows: local CTCBase model.

## Slips
- 0x0052C7E0 (a standing held row) was in the pool as (a) and went through the clang-only generator (no lock, no VC7.1 compile, not
  gated); the stay-off lists (work/reserved.txt: standing held rows + Codex RESERVED pass 26-31; T3_PORT_QUEUE mentions) were applied at
  batch selection and in STATUS, not in TRIAGE.tsv itself.
- The ACCEPT set was first finalized without filtering the triage flags; advisor review caught pdb_sets = one (2 rows) and the
  re-parented renamed stub (1 row): held after the fact (post483.py holds file), locks released.
- census: 2 census sources failed clang precheck after the census compile had started (0x0077F510 OWN, 0x007E8A40 INC); I stopped my
  own defobj job (its PIDs), relaunched without them; both name the method only in comments (text check, evidence in NOTES).
- work/pretest_b1.sh was rewritten in place for b2 (b1's test prechecks had already passed; pre.log holds them).

## Triage counts per class (top 30; full list work/triage_counts.tsv)
| class | a | b | c | d |
|---|---|---|---|---|
| CMouseDX | 0 | 0 | 0 | 11 |
| CMemoryAllocatorFixedSize | 0 | 0 | 0 | 10 |
| NUISystem::CComponent | 7 | 0 | 0 | 1 |
| CTCTavernGameSpotTheAddition | 7 | 0 | 0 | 0 |
| NUISystem::CList | 6 | 0 | 0 | 0 |
| NUISystem::CDynamicList | 1 | 0 | 4 | 0 |
| CTCInventoryWeapons | 3 | 0 | 0 | 2 |
| CTCTavernGame | 0 | 0 | 0 | 5 |
| CTCDParticleEmitter | 5 | 0 | 0 | 0 |
| CTCTavernGameShoveHaPenny | 5 | 0 | 0 | 0 |
| CTCTavernGameCoinGolf | 5 | 0 | 0 | 0 |
| CGameScriptInterface | 0 | 0 | 0 | 5 |
| NUISystem::CChangingStateComponent | 4 | 0 | 0 | 0 |
| NUISystem::CMouseCursor | 1 | 0 | 3 | 0 |
| CTCInventoryExperience | 4 | 0 | 0 | 0 |
| CTCInventory | 4 | 0 | 0 | 0 |
| CTCInventoryMap | 3 | 0 | 0 | 1 |
| CTCPhysicsControlled | 4 | 0 | 0 | 0 |
| CEngine | 4 | 0 | 0 | 0 |
| CTCActionUseBuyHouse | 1 | 0 | 0 | 2 |
| NUISystem::CSpellContainerList | 0 | 0 | 0 | 3 |
| CTCInventoryQuests | 1 | 0 | 0 | 2 |
| CTCQuickAccessMenu | 3 | 0 | 0 | 0 |
| CTCPhysicsBase | 0 | 0 | 0 | 3 |
| CTCEmoteIcon | 3 | 0 | 0 | 0 |
| CTCPhysicsLight | 3 | 0 | 0 | 0 |
| CTCHighlightItem | 3 | 0 | 0 | 0 |
| CTCSwitchableNavigation | 3 | 0 | 0 | 0 |
| CTCTavernGameCardSorting | 3 | 0 | 0 | 0 |
| CTCTavernGameCardPairs | 3 | 0 | 0 | 0 |
