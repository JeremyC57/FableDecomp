# PLAN4 kit P4A_F1A: F1's two-source name corrections, letters-only part: 30 selves take their PDB virtual / access / const spellings (30 tracker moves)

Staged and gated; nothing is landed. PLAN4 agent A, round 9: the first kit of the F1 PDB-hint family (`agree_unverified` rows whose landed name
already has the PDB method name but the wrong signature letters) under ruling R11 (placement needs two sources, name-blind).

- Gated on origin tip 2b948622ee (`logs/GATED_AT.txt`, `logs/land_check.log`). The last line is `KIT_P4A_F1A_GATES_PASS` (run 2).

**Tracker moves: 30**, all `agree_unverified -> agree_pdb`. EXPECTED_MOVES.tsv equals the tracker at step 8 (dry run: `logs/TRACKER_DRY.txt`).
No address gains a spelling. Each move is also a name correction (the self now carries the exact PDB spelling: `virtual`, access, const).

| tracker moves | count |
|---|---:|
| agree_unverified -> agree_pdb, R11 tier A (both PDBs' object order) | 4 |
| agree_unverified -> agree_pdb, R11 tier B + VSLOT | 26 |
| per kit (P4A_F1A) | 30 |

Tier A rows in the kit: 0x0053D3B0, 0x00723C20, 0x00723C80, 0x00799320 (both PDBs' object order). The other 26 are tier B plus a vftable-slot
check (VSLOT: the address sits in the hint class's own RTTI vftable at the slot the table names; checked per row, the hint's class is in the
slot list every time).

## Scope and counts (F1 two-source rows, `c7/f1_proof_r11.tsv`)
The proof table has 9 tier A rows and 63 tier B rows with an independent check (62 `B` + 1 `B!` 0x00948D40, whose `!` marks a conflict; it is
held out). This kit takes the letters-only kind: the self's PDB spelling differs from the landed one only in the access / virtual / const
letters, no parameter type changes, no binder (the census lists no other object that references the old spelling).

| kind | screened | passed | failed | unopened |
|---|---:|---:|---:|---:|
| F1 letters-only (access / virtual / const), no binder | 36 | 30 | 0 | 6 dropped before the gate (below) |
| F1 signature changes or binders (next kit, P4A_F1B) | 35 | - | - | 35 |
| F1 `_W` hint (0x00A10720: wchar re-mangling, R6b) | 1 | - | - | 1 |

Dropped before the gate, without a build round spent on a fix (each is a one-PDB-proof name the next kit or a header round can take):
- 0x0075D8F0, 0x00661FC0, 0x007E8460, 0x0077B0D0: the class's vptr is a data word in a shared engine header (engine/CTCBase.h,
  engine/CThingCreatureBase.h through a donor include); `virtual` would shift every member. Needs a header round (no header edits here).
- 0x007D8140: CTCTavernGame comes from engine/CTCTavernGame.h through a donor include (same vptr word).
- 0x00802420: the const `GetTargetedPos` calls the non-const callee CTCBase::GetTargetedThing; the callee's own spelling would change.

## Rows (30 owners in place, all respelt selves; no binder, no source renamed, no shared header changed)
Every change is to the row-local class model and the definition's `const`; the function bytes are unchanged (lane probe `cmpall`: BYTES EQ
30 / 30 against HEAD, symbol diff = the respelt self only, no new `??_7` / RTTI symbol). Adding `virtual` gives a row-local model a vptr, so
where the model spelled the vptr as data (a `void*` word or the first 4 bytes of a pad) that word goes; where a qualified base call needs the
base at offset 0, the empty or pad-only base model becomes polymorphic (`virtual void v00();`, the convention of the landed models).
Bare `// Leaf:` lines are completed with the full spelling.

| row | new self (Ego_r + FableWin) | was | R11 | check | model change |
|---|---|---|---|---|---|
| 0x0053D3B0 | `?ChangeState@CMenuEntry@NUISystem@@UAEXK@Z` | `?ChangeState@CMenuEntry@NUISystem@@QAEXK@Z` | A | tier A (both PDBs' object order) | CComponent model: the `void* VTable` data word becomes `virtual void v00();`, the hand-made slot reads go through `*reinterpret_cast<M**>(this)` |
| 0x00574647 | `?ProcessButtonAHeld@CTCInventoryExperience@@UAEXXZ` | `?ProcessButtonAHeld@CTCInventoryExperience@@QAEXXZ` | B | VSLOT CTCInventoryExperience@54 | empty CTCInventoryBase model made polymorphic (`virtual void v00();`), lead pad 0x1C -> 0x18 |
| 0x0057469F | `?ProcessButtonXHeld@CTCInventoryExperience@@UAEXXZ` | `?ProcessButtonXHeld@CTCInventoryExperience@@QAEXXZ` | B | VSLOT CTCInventoryExperience@56 | same as 0x00574647 |
| 0x005C2F27 | `?OpenInventory@CTCInventoryWeapons@@UAEXXZ` | `?OpenInventory@CTCInventoryWeapons@@QAEXXZ` | B | VSLOT CTCInventoryWeapons@30 | CTCInventoryBase_Weapons model made polymorphic, lead pad 0x68 -> 0x64 |
| 0x005C311A | `?GetItemOfTypeInInventory@CTCInventoryWeapons@@UAEPAVCThing@@J@Z` | `?GetItemOfTypeInInventory@CTCInventoryWeapons@@QAEPAVCThing@@J@Z` | B | VSLOT CTCInventoryWeapons@47 | `virtual` / access / const on the declaration only |
| 0x006B12E0 | `?SetRHSetAsFlushOnGround@CTCPhysicsBase@@UAEXXZ` | `?SetRHSetAsFlushOnGround@CTCPhysicsBase@@QAEXXZ` | B | VSLOT CTCPhysicsBase@78 | `virtual` / access / const on the declaration only |
| 0x006B1360 | `?Move@CTCPhysicsBase@@UAEXXZ` | `?Move@CTCPhysicsBase@@QAEXXZ` | B | VSLOT CTCPhysicsBase@87 | `virtual` / access / const on the declaration only |
| 0x007275C0 | `?OnCreate@CTCSimpleAppearanceMorph@@UAEXXZ` | `?OnCreate@CTCSimpleAppearanceMorph@@QAEXXZ` | B | VSLOT CTCSimpleAppearanceMorph@4 | `virtual` / access / const on the declaration only |
| 0x007498E0 | `?OnCreate@CTCNoise@@UAEXXZ` | `?OnCreate@CTCNoise@@QAEXXZ` | B | VSLOT CTCNoise@4 | `virtual` / access / const on the declaration only |
| 0x00750730 | `?OnCreate@CTCChest@@UAEXXZ` | `?OnCreate@CTCChest@@QAEXXZ` | B | VSLOT CTCChest@4 | the `void*` vptr data word removed (the compiler places the vptr) |
| 0x00757760 | `?FrameUpdate@CTCWound@@UAEXXZ` | `?FrameUpdate@CTCWound@@QAEXXZ` | B | VSLOT CTCWound@9 | `virtual` / access / const on the declaration only |
| 0x00757C90 | `?OnSerialise@CTCWound@@UAEXAAVCPersistContext@@_N@Z` | `?OnSerialise@CTCWound@@QAEXAAVCPersistContext@@_N@Z` | B | VSLOT CTCWound@1 | `virtual` / access / const on the declaration only |
| 0x0077CB60 | `?OnInitialActivate@CTCHighlightItem@@UAEXXZ` | `?OnInitialActivate@CTCHighlightItem@@QAEXXZ` | B | VSLOT CTCHighlightItem@6 | local CTCBase: `void* __vftable` -> `virtual void v00();` |
| 0x007BAF00 | `?LeavingRegion@CTCTrespasser@@UAEXXZ` | `?LeavingRegion@CTCTrespasser@@QAEXXZ` | B | VSLOT CTCTrespasser@28 | own `void* __vftable` word removed; empty local CTCBase made polymorphic |
| 0x007C7840 | `?OnInitialActivate@CTCTurncoat@@UAEXXZ` | `?OnInitialActivate@CTCTurncoat@@QAEXXZ` | B | VSLOT CTCTurncoat@6 | the `void*` vptr data word removed (the compiler places the vptr) |
| 0x007D7BA0 | `?EndRound@CTCTavernGameSpotTheAddition@@UAEXXZ` | `?EndRound@CTCTavernGameSpotTheAddition@@QAEXXZ` | B | VSLOT CTCTavernGameSpotTheAddition@33 | local CTCTavernGame model made polymorphic, lead pad 0x21 -> 0x1D |
| 0x007DA090 | `?SelectCard@CTCTavernGameCardBlackjack@@UAE_NXZ` | `?SelectCard@CTCTavernGameCardBlackjack@@QAE_NXZ` | B | VSLOT CTCTavernGameCardBlackjack@59 | `virtual` / access / const on the declaration only |
| 0x007E5680 | `?DrawPreparePrimitivesForRendering@CTCBetting@@UAEXABVCEnginePrimitivePrepareInfo@@@Z` | `?DrawPreparePrimitivesForRendering@CTCBetting@@QAEXABVCEnginePrimitivePrepareInfo@@@Z` | B | VSLOT CTCBetting@11 | the `void*` vptr data word removed (the compiler places the vptr) |
| 0x007EA510 | `?OnCreate@CTCTargeted@@UAEXXZ` | `?OnCreate@CTCTargeted@@QAEXXZ` | B | VSLOT CTCTargeted@4 | the `void*` vptr data word removed (the compiler places the vptr) |
| 0x007F04B0 | `?OnCreate@CTCResurrectionItem@@UAEXXZ` | `?OnCreate@CTCResurrectionItem@@QAEXXZ` | B | VSLOT CTCResurrectionItem@4 | lead `_pad0[0x4]` (the vptr) removed |
| 0x007F98E0 | `?OnInitialActivate@CTCTargetingSpirit@@UAEXXZ` | `?OnInitialActivate@CTCTargetingSpirit@@QAEXXZ` | B | VSLOT CTCTargetingSpirit@6 | local CTCTargetingBase: `void* __vfptr` -> `virtual void v00();` |
| 0x007FC8E0 | `?OnInitialActivate@CTCKraken@@UAEXXZ` | `?OnInitialActivate@CTCKraken@@QAEXXZ` | B | VSLOT CTCKraken@6 | the `void*` vptr data word removed (the compiler places the vptr) |
| 0x00723C80 | `?GetRHSet@CTCPhysicsStandard@@UBE?AVCRightHandedSet@@M@Z` | `?GetRHSet@CTCPhysicsStandard@@QBE?AVCRightHandedSet@@M@Z` | A | tier A (both PDBs' object order) | lead pad 0x50 -> 0x4C (the vptr) |
| 0x007F5950 | `?GetTargetedPos@CTCTargetingBase@@UBE_NAAVC3DVector@@M@Z` | `?GetTargetedPos@CTCTargetingBase@@QBE_NAAVC3DVector@@M@Z` | B | VSLOT CTCTargetingAI@37 | own `void* __vfptr` word removed; empty local CTCBase made polymorphic |
| 0x006B11A0 | `?IsOnAnyStationarySurface@CTCPhysicsBase@@UBE_NXZ` | `?IsOnAnyStationarySurface@CTCPhysicsBase@@QAE_NXZ` | B | VSLOT CTCPhysicsBase@54 | `virtual` / access / const on the declaration only |
| 0x00723C20 | `?GetFacingVector@CTCPhysicsStandard@@UBE?AVC3DVector@@M@Z` | `?GetFacingVector@CTCPhysicsStandard@@QAE?AVC3DVector@@M@Z` | A | tier A (both PDBs' object order) | `virtual` / access / const on the declaration only |
| 0x0076E260 | `?OnSetInLimbo@CTCWeaponTrail@@EAEX_N@Z` | `?OnSetInLimbo@CTCWeaponTrail@@QAEX_N@Z` | B | VSLOT CTCWeaponTrail@16 | `virtual` / access / const on the declaration only |
| 0x007EECF0 | `?OnInitialActivate@CTCSmashableBase@@MAEXXZ` | `?OnInitialActivate@CTCSmashableBase@@QAEXXZ` | B | VSLOT CTCSmashableBarrier@6 | local CTCBase: `void* __vftable` -> `virtual void v00();` |
| 0x00799320 | `?OnDie@CTCShopKeeper@@UAEXXZ` | `?OnDie@CTCShopKeeper@@QAEXXZ` | A | tier A (both PDBs' object order) | the `void*` vptr data word removed (the compiler places the vptr) |
| 0x00787780 | `?OnInitialActivate@CTCBob@@UAEXXZ` | `?OnInitialActivate@CTCBob@@QAEXXZ` | B | VSLOT CTCBob@6 | the `void*` vptr data word removed (the compiler places the vptr) |

## Tables
- reloc_bindings: no line (no table line names an old or new spelling; the census lists no binder of any of the 30 old spellings).
- self_symbols: 28 respelt in place, 2 added (0x00787780 and 0x00799320 had no line; their grade comes from reloc_audit).
  Step 3c 1,021 -> 1,021, widened or new 0.
- descriptive_names: none (every placement is two-source).
- RESIDUAL_OK: none needed (step 3b: residual binders 0).

## Gates (`logs/land_check.log`, run 2)
- Run 1 stopped at step 4 (regrade 2 / 30) on strict-header HEADER_POLICY: the rows' existing row-local models of classes with shared headers.
  HEAD has the same warnings (step 1e: 0 gained), so the rows go in HDR_AS_HEAD.txt (30 lines), as in P4A_C7A. Run 2 is on the same tip.
- **1:** include_gate 30 paths, 0 includer lines, 0 not carried. **1e:** 0 gained warnings, 3 notes (`logs/HDR_GATE.txt`: a declaration added to the
  row-local CTCBase model of 0x007BAF00 and 0x007F5950 and the row-local CTCTavernGame model of 0x007D7BA0, the `virtual void v00();` lines).
- **3:** 0 table lines; multi-target unchanged. **3c:** 1,021 -> 1,021, widened or new 0; 30 respelt selves, 0 descriptive lines on an old
  spelling. **3d:** 28 symbols leave the tables; 0 are still a live self. **3b:** residual binders 0.
- **4:** 30 / 30 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf). 4b: no header staged.
- **5:** pk_all EQ 16, NOADDR 154, **NEQ 0**; debt copies changed 0; 7 owner NEQ copies their HEAD objects also have, unchanged. No-home copies
  gained: 0 stopping, 1 listed (unbooked, unreached: 0x00750730 now emits a pick-any `?GetInterface@CThing@@QAE_NJPAPAVCTCBase@@@Z` copy of its
  row-local inline template; `logs/NOHOME_gained.txt`).
- **6:** vtgate2: 1 object with a vftable (0x007BAF00, the CIntelligentPointer<CThing> vftable), 1 OK, unchanged from HEAD; 0 VT_ACCEPT lines.
- **6b:** strong-definition 0 clashes, 1 HEAD debt (judged by the link). New-self definers (N4_TOOLS3): 0 outside objects define any of the 30
  new selves; S2_CST-2 new-self check: 870 candidate objects read, 0 define a new self, outside copies listed 0. Selection changes 0.
- **7 / 7b:** in-place kit; owner link of 30 new objects: LNK2005 / LNK1169 0 (HEAD 0), gained 0. **7d:** LEAFEQ PASS 30 / 30.
- **8:** moves 30 == expected 30; 0 addresses gain a spelling. 8b: 0 T3 lines.
- **N1_TOOLS3 lines:** NEQ 0; bookings 0; reached no-home copies stopping 0, listed 1 (above); outside copies listed 0; 3d uncleared 0.
- Multi-target unchanged; step 3c 1,021 -> 1,021. LNK2005: 0 gained, 0 removed. LNK1169: 0 in both links.

## T3
- Added: none. Fixed: none. T3 lines that name a kit address as a binder of another address (untouched, about other rows): nf288 (0x007D7BA0),
  nf289 (0x005C311A), nf302 (0x00574647 / 0x0057469F / 0x005C2F27), nf303 (0x007EA510), nf306 (0x007E5680 / 0x007FC8E0), nf308 (0x00757760),
  nf310 (0x007D7BA0).

## Landing block
- **Queue subject:** `land: F1's letters-only name corrections, 30 selves take their two-source PDB virtual / access / const spellings, 30 tracker moves (PLAN4 kit P4A_F1A)`
- **Body:** `30 selves respelt in place (row-local models only: virtual / access / const on the declaration, the vptr data word replaced by the compiler's), no binder, no table line, no shared header; 30 tracker moves agree_unverified -> agree_pdb (R11: 4 tier A, 26 tier B + VSLOT). Each is also a name correction onto the exact PDB spelling.`

EXPECTED_MOVES.tsv: 30 lines (`agree_unverified -> agree_pdb`).
