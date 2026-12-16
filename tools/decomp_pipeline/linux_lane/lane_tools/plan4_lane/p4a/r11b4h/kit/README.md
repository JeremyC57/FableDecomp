# PLAN4 kit P4A_R11B4H: CTCBase slot-2 OnRemove rows, second part: 7 forwarders on guarded header opt-ins (14 tracker moves)

Staged and gated; nothing is landed. This is PLAN4 agent A, round 13. It follows P4A_R11B4 (landed 62b2e50e40) and closes the CTCBase slot-2
OnRemove family (R11d item e): 17 of 17 rows.

Rulings: R11b, R11d (c, e), F1-H1, **F1-H2** (option a: claim the 7 headers, carry each class's vftable emitters as owners; headers claimed at eb44b16efa), NAME-R1.

- Gated on origin tip fe02f6e81a, which has P4A_R11B4 landed (`logs/GATED_AT.txt`, `logs/land_check.log`). The last line is `KIT_P4A_R11B4H_GATES_PASS`.
- **Queue subject:** `land: CTCBase slot-2 OnRemove rows, second part: 7 forwarders take ?OnRemove@<Class>@@UAEXXZ on guarded header opt-ins, 7 FinalCleanup splits cleared, CTCBulletTime vftable slot 2 fixed, 14 tracker moves (PLAN4 kit P4A_R11B4H)`
- **Body:** `7 extern "C" forwarder stand-ins (0x0079D7D0 CTCBulletTime, 0x007A0D80 CTCWillLightning, 0x007A7BE0 CTCBattleCharge, 0x007C9170 CTCFireballSpell, 0x007C4420 CTCHealLife, 0x007CD990 CTCBurntEffect, 0x007CF0A0 CTCCreatureTintEffect) become OnRemove() { FinalCleanup(); } (Ego_r + FableWin public virtual; R11b base anchor CTCBase 0x006867F0 at slot 2; proof R11B_PROOF.tsv) through a new guard FABLE_RETAIL_<CLASS>_ONREMOVE in each claimed header (override of the existing slot 2, declaration only; ruling F1-H2). Their 7 _ForwardTarget_ table lines go, which clears the split at each FinalCleanup target. The 14 vftable emitters are owners: 0x0079D360 defines the BulletTime guard and its slot 2 turns OK (VT_ACCEPT, improvement only), 5 owners get complete Leaf lines, 8 are unchanged; 4 local-model emitters keep slot 2 BAD (one T3 class line each). Manifest / oracle / label relabel of the 7 rows. 14 tracker moves.`

**Tracker moves: 14** (EXPECTED_MOVES = the tracker dry run, `logs/TRACKER_DRY.txt`; step 8 "moves 14 expected 14").

| kind | rows | moves |
|---|---:|---:|
| forwarder -> `OnRemove() { FinalCleanup(); }`, agree_unverified -> agree_pdb | 7 | 7 |
| its FinalCleanup target, `_ForwardTarget_` split cleared, split_fixable -> agree_pdb | 7 (0x0079D2D0, 0x007A0950, 0x007A75F0, 0x007C90A0, 0x007C4320, 0x007CD930, 0x007CF040) | 7 |
| per kit (P4A_R11B4H) | 7 selves + 14 emitter owners | 14 |

Split cleared at each FinalCleanup target (bonus): yes, for all 7.

## Headers (7 claimed; each a guarded add-only opt-in, droppable alone)
Each new guard `FABLE_RETAIL_<CLASS>_ONREMOVE` declares `virtual void OnRemove();`, an override of CTCBase slot 2, so there is no new slot.
- Where the header lacks it, the guard also declares the private `void FinalCleanup();`: CTCHealLife, CTCBurntEffect, CTCCreatureTintEffect.
- Only this kit's rows define the guards: the 7 OnRemove rows and the emitter 0x0079D360. Step 4b covers the transitive includers.
- FABLE_STATIC_ASSERT_AT is pinned first where the asserts were unpinned: CTCFireballSpell.h 75, CTCBurntEffect.h 20, CTCCreatureTintEffect.h 21.

| header | guard placed after | includers |
|---|---|---:|
| CTCBulletTime.h | the retail branch's VSLOTS2 block | 26 |
| CTCWillLightning.h | VSLOTS3 | 16 |
| CTCBattleCharge.h | VSLOTS | 11 |
| CTCFireballSpell.h | VSLOTS2 | 6 |
| CTCHealLife.h | before StartHealingEffect (+ FinalCleanup) | 5 |
| CTCBurntEffect.h | after StatGetInterfaceType, inside PASS30 (+ FinalCleanup) | 1 |
| CTCCreatureTintEffect.h | after StatGetInterfaceType, inside PASS31 (+ FinalCleanup) | 2 |

## Rows
Each row is BYTES EQ against HEAD. The only changes are the self (`_CTCX_FinalCleanup` -> `?OnRemove@CTCX@@UAEXXZ`) and the callee
(`_ForwardTarget_<t>` -> `?FinalCleanup@CTCX@@AAEXXZ`). That callee is each target's landed self and the spelling its OnKill sibling already binds.
- The preambles are minimal: the guard, the define set of the OnKill sibling's VSLOTS block, and the header.
- HealLife, BurntEffect and CreatureTintEffect take CCHARSTRING, CTCBASE, CTHING and CINTELLIGENTPOINTER. Without the last two, VC7.1 spins until the timeout.

## Emitter owners (F1-H2) and their slot-2 verdicts
14 ctor rows emit the 7 vftables. Each class has two, a CThing& ctor and a destructor unit.

| emitter | class | table | slot-2 verdict |
|---|---|---|---|
| 0x0079D360 | CTCBulletTime | 28 slots, shared header | **improved**: defines the guard; slot 2 reads `?OnRemove@CTCBulletTime@@UAEXXZ` OK. The object differs from HEAD only in that vftable relocation (and `$L` numbers). VT_ACCEPT, `logs/vt_0079d360.expected`, HEAD verdict `logs/vt_0079d360.head.txt`. `// Flags: none` dropped (the flags check rejects it against an empty catalog; HEAD debt). Its test gains the guard and a `CTCBulletTime::OnRemove` link stub. |
| 0x007CF0B0 | CTCCreatureTintEffect | 28 slots, local model | **improved, row unchanged**: its model already declares OnRemove, so slot 2 now matches the table's new self |
| 0x007A09B0 | CTCWillLightning | 28 slots, local model | unchanged BAD (`?OnRemove@CTCBase`): T3 class line |
| 0x007A71B0 | CTCBattleCharge | 28 slots, local model | unchanged BAD: T3 class line |
| 0x007CDFE0 | CTCBurntEffect | 28 slots, local model | unchanged BAD: T3 class line |
| 0x007CF110 | CTCCreatureTintEffect | 28 slots, local model | unchanged BAD: T3 class line |
| 0x0079D110, 0x007A07F0, 0x007A73F0, 0x007C8760, 0x007C87F0, 0x007C3F10, 0x007C4BD0, 0x007CDC20 | the others | 1-slot tables (local models with a placeholder virtual) | no slot 2: unchanged |

- 5 of these owners had bare or missing `// Leaf:` lines, now completed (comment-only): 0x0079D110, 0x007A07F0, 0x007C8760, 0x007C87F0, 0x007C4BD0.

## Tables
- reloc_bindings: 7 deletes (`_ForwardTarget_<target>`).
- self_symbols: 7 replaced in place. Step 3c is unchanged, 0 widened.
- MANIFEST_RELABEL: 7 lines (FinalCleanup -> OnRemove; STANDIN_LEAF reads the oracle name, see P4A_R11B4). LABELS: 7. CATALOG_EDITS: empty.
- T3_ADD: 4 class lines (above). VT_ACCEPT: 1 line.

## Gates (`logs/land_check.log`)
Run 5 at the tip above.
- **1:** include_gate 14 paths, 0 includer lines. **1e:** 0 gained warnings. HDR_AS_HEAD lists the 21 owners.
- **2:** relabel 7 rows. **3:** 7 table lines; multi-target 44 -> 44. **3c:** 1,019 -> 1,019, 0 widened.
- **3d / 3b:** 14 symbols leave the tables (7 old selves, 7 `_ForwardTarget_`); none is live; residual binders 0.
- **4:** 21 / 21 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf). No STANDIN_LEAF on the 7 rows.
- **4b:** header equivalence over 69 includers of the 7 headers: 8 differ, and all 8 are kit rows (the 7 OnRemove rows and 0x0079D360).
- **5:** pk_all EQ 69, NOADDR 353, **NEQ 0**. Debt copies changed 0; 18 owner NEQ copies their HEAD objects also have, unchanged. No-home copies gained: 0 stopping, 0 listed.
- **6:** vtgate2 on 14 objects with a vftable: 13 OK (owners: same verdict as HEAD), 1 as recorded in VT_ACCEPT (0x0079D360, improvement only).
- **6b:** strong-definition 0 clashes, 7 HEAD debt (judged by the link); new-self definers 0; S2_CST-2 140 candidate objects, 0 define a new self.
- **7b:** owner link rc 145 with 3 LNK2005 / LNK1169 lines, the same 3 as the HEAD owner objects, so 0 gained. They are the emitter pairs' dtors, each defined in both units of its class: `logs/LNK2005_owner_link_same_as_HEAD.txt`. **7d:** LEAFEQ PASS for all 13 LEAFEQ lines.
- **8:** moves 14 == expected 14; 0 addresses gain a spelling. **8b:** 4 T3 lines added.
- **N1_TOOLS3 lines:** NEQ 0; bookings 0; reached no-home copies 0; outside copies listed 0; 3d uncleared 0.
- LNK2005: 0 gained, 0 removed (3 HEAD-debt lines kept apart from LNK1169). LNK1169: as HEAD.
- Pilot run 4 at 461d3dfe01 (before R11B4 landed) also passed: `logs/land_check_pilot_run4_pre_R11B4_at_461d3dfe01.log`. Earlier pilot runs stopped on the `Flags: none` line (run 1), the 0x0079D360 test link stub (run 2) and the expected step-6 improvement before VT_ACCEPT was recorded (run 3).

## Passed / failed / unopened per kind
| kind | screened | passed | failed | unopened |
|---|---:|---:|---:|---:|
| forwarder on a guarded header opt-in | 7 | 7 | 0 | 0 |
| emitter slot 2 fixable by the guard | 6 full tables | 2 (one by the guard, one by the table) | 0 | 4 (local models: T3) |
