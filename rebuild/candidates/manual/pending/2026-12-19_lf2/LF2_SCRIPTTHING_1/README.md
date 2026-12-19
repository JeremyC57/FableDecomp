# LF2_SCRIPTTHING_1: four entity-script Init rows move off the CScriptThingRuntime stand-in onto the shared headers

Link-first kit (LF2). It covers four HOLDS.tsv items:
- 0x00F09830 split_alias (caller 0x00F09640);
- 0x00D9D4F0 split_fixable;
- 0x00D169E0 caller_respell;
- 0x00E1F3E0 caller_respell.

It ports four landed rows in place, respells two landed slot-4 rows to their PDB template names (rule 3 pilot homes 5-6 of 20), and fixes their table lines. Plain C++, no asm, no header change.

## Rows
All four sources are the Codex pass 33 return units (`pending/2026-12-14_codex_pass33_return/respell/<addr>`), with full comment headers. Each grades RELOCATION_MATCH, with no NEQ copy.

| row | callback (landed self, PDB spelling) | thread vftable |
|---|---|---|
| 0x00F09640 CAT_BanditContact::Init | WatchForHeroAttackOnContact 0x00F09950, WatchForContactDeath 0x00F09830 | 0x012F7EBC |
| 0x00D9D4F0 CQ_HobbeToothWhisper::Init | CheckToSeeIfWhisperHit 0x00D9D650 | 0x012D6BF0 |
| 0x00D169E0 CBH_GangDeputy2::Init | CQ_BountyHuntScript::WatchForDeputy2Killed 0x00D16AF0 | 0x012CA5E0 |
| 0x00E1F3E0 CAttackingBandit::Init | WatchForBanditDead 0x00E1F520 | 0x012E15D0 |

- **Models removed:** the local CScriptThingRuntime / CScriptThingStored models, the invented thread classes (CSpawnedFuncAmbush / CSpawnedFuncWhisper / CSpawnedFuncPhase3), and the per-script `Add` members are gone from these rows.
- **What they use now:** CScriptThing, the PDB template CSpawnedFunc1<parent, CScriptThing>, and CScriptBase::AddSpawnedFunction (0x00CB7E50).
- **0x00D169E0:** it no longer uses the CQ_AmbushTradersScript stand-in for its parent. The parent is NScript::CQ_BountyHuntScript (Ego_r.pdb).
- **0x00E1F3E0:** it drops the GSI member-pointer union bridge.
- **Device (precedent: landed 0x00E6AAC0):** `inline_depth(0)` around a forceinline explicit specialization of the CSpawnedFunc1 constructor. It keeps the stored CScriptThing copy an out-of-line call while the by-value argument copy expands, as in retail. The two-view-CScriptThing Revisit line stays, as in 0x00E6AAC0 (docs/pipeline/INLINE_DEPTH_REVISIT.md).

## Respelt slot-4 rows (rule 3 pilot homes 5-6 of 20, granted by the coordinator)
- 0x00F06370 -> `?SuspendableProcess@?$CSpawnedFunc1@VCQ_AmbushTradersScript@NScript@@VCScriptThing@@@@UAEXXZ` (FableWin only).
- 0x00D9D8F0 -> `?SuspendableProcess@?$CSpawnedFunc1@VCQ_HobbeToothContestScript@NScript@@VCScriptThing@@@@UAEXXZ` (FableWin only).
- Form: the wave 35c explicit instantiation of the member on engine/CSpawnedFunc1.h, as the landed 0x00D16780 / 0x00E1F5E0, with the parent class from its shared header (the include set of its Init row, plus the same inline CScriptThing copy and destructor). Both grade RELOCATION_MATCH, and the leaf is now a pick-any COMDAT.
- Why pick-any is faithful: in retail, the only reference to either address is the vftable slot-4 dword (.text scan), and each ported Init unit emits an identical pick-any copy.
- Catalog: MANIFEST_RELABEL.tsv renames both rows in functions.tsv to `SuspendableProcess` of their CSpawnedFunc1 class (was the address-named `_unattributed` label).
- Retired: the address-named placeholder selves (member Fire on a local event / dispatcher model) and their `??_7CEvent_<addr>@@6B@` stand-ins for the CScriptThing table 0x01238C8C. The source and test paths keep their old file names; the tests are host models and still pass.
- Link items before and after:

| address | before | after |
|---|---|---|
| 0x00F06370 | placeholder self; the 0x00F09640 copy booked `addr:` as a no-home copy | the PDB self, a table home for the Init copy; vtnortti slot 4 OK |
| 0x00D9D8F0 | placeholder self; the 0x00D9D4F0 copy booked `addr:` as a no-home copy | the PDB self, a table home for the Init copy; vtnortti slot 4 OK |
| 0x01238C8C | also bound as `??_7CEvent_00f06370@@6B@` / `??_7CEvent_00d9d8f0@@6B@` | only `??_7CScriptThing@@6B@` |

## vtgate2
None of the four CSpawnedFunc1 vftables (0x012F7EBC, 0x012D6BF0, 0x012CA5E0, 0x012E15D0) has RTTI: vftable-4 is not a COL. vtgate2 therefore prints "retail vftable not found" for each Init row, where HEAD printed the same line for its stand-in table names.
VT_ACCEPT.tsv records that verdict for the four rows, with `logs/vt_<addr>.expected`. `logs/vtnortti_<addr>.txt` gives the no-RTTI rerun (retail table taken from the binding table): GATE2 OK for all four once the slot-4 respells are in (precedent: g03 0x00F277F0).
- Before (HEAD): `??_7CSpawnedFuncAmbush@@6B@ retail vftable not found` (and the CScriptThingRuntime / Whisper / Phase3 lines).
- After: `??_7?$CSpawnedFunc1@V<parent>@NScript@@VCScriptThing@@@@6B@ retail vftable not found`. vtnortti: slots 7 OK.

## Table changes
- **Callback stand-in spellings deleted:**
  - WatchForHeroAttackOnContact 0x00F09950 and WatchForContactDeath 0x00F09830;
  - CheckToSeeIfWhisperHit 0x00D9D650;
  - `CQ_AmbushTradersScript::WatchForDeputy2Killed` 0x00D16AF0;
  - WatchForBanditDead 0x00E1F520.

  In each case the landed self at that address already defines the PDB `...QAEXVCScriptThing@@@Z` spelling, which is what the callers now reference.
- **Row-only stand-ins deleted:**
  - `?Add@CQ_HobbeToothContestScript...CSpawnedFuncWhisper` and `?Add@CQR_EscortTraderScript...CSpawnedFuncPhase3` (both 0x00CB7E50, now the PDB AddSpawnedFunction);
  - `??_7CEvent_00f06370@@6B@` and `??_7CEvent_00d9d8f0@@6B@` (0x01238C8C), used only by the old placeholder models;
  - `??_7CSpawnedFuncWhisper@@6B@` 0x012D6BF0, replaced by `??_7?$CSpawnedFunc1@VCQ_HobbeToothContestScript@NScript@@VCScriptThing@@@@6B@`. A .text scan shows only 0x00D9D4F0 stores 0x012D6BF0.
- **Left alone:** shared stand-in lines that other landed rows still reference (CScriptThingStored / CScriptThingRuntime, `??_7CSpawnedFuncPhase3@@6B@` 0x012CA5E0, which 0x00D167C0 / 0x00D16BB0 also store, the CSpawnedFuncAmbush table, and `?Add@CQ_AmbushTradersScript@@...`). They go when their last users are ported.
- **RESIDUAL_OK.tsv:** it records the step 3b hits. Each hit is either a landed callee row that uses the PDB spelling, or a host-model test with its own local class.

## No-home copies
Each leaf stores its CSpawnedFunc1 vftable. NOHOME_BOOK.tsv books the two template copies each one reaches: the deleting destructor (slot 0) and SuspendableProcess (slot 4). All 8 grade NOHOME_EQ. The two SuspendableProcess bookings at 0x00F06370 / 0x00D9D8F0 are dropped, because those are now table homes (respelt selves); the other 6 bookings stay:

| vftable | ??_G (slot 0) | SuspendableProcess (slot 4) |
|---|---|---|
| 0x012F7EBC | 0x00F09C70 | 0x00F06370 |
| 0x012D6BF0 | 0x00D9DA90 | 0x00D9D8F0 |
| 0x012CA5E0 | 0x00D172E0 | 0x00D16780 |
| 0x012E15D0 | 0x00E1F780 | 0x00E1F5E0 |

## Tracker moves
8 addresses move: 0x00F09830, 0x00F09950, 0x00D9D650, 0x00D16AF0 and 0x00E1F520 (split_fixable -> agree_pdb), 0x012D6BF0 (agree_unverified -> agree_pdb), and 0x00F06370 / 0x00D9D8F0 (standin -> agree_pdb).

## Tests
The landed host-model tests are unchanged. They model the behaviour with local classes and link no row.

## Landing
- Queue subject: `land: move four entity-script Init rows off the CScriptThingRuntime stand-in and respell two CSpawnedFunc1 slot-4 rows`
- Body: `The pass 33 ports of 0x00F09640, 0x00D9D4F0, 0x00D169E0 and 0x00E1F3E0 use CScriptThing and CSpawnedFunc1<parent, CScriptThing>. The kit drops the callback stand-in bindings (0x00F09950, 0x00F09830, 0x00D9D650, 0x00D16AF0, 0x00E1F520) and two row-only Add stand-ins, rebinds 0x012D6BF0 to its PDB template table, respells the slot-4 rows 0x00F06370 and 0x00D9D8F0 to their FableWin CSpawnedFunc1 SuspendableProcess names (rule 3 pilot homes 5-6), and books the reached template copies.`
