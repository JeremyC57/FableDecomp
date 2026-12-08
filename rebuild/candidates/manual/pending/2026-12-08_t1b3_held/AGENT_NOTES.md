# Agent T1B3 notes (tier-1b, brief 2026-12-06_alloc_factories/BRIEF_T1B3.md)

## Count
(running) see batches/ and HELD.tsv.

## Rows
- 0x00EEA240 FollowThread: HELD (inline split; see HELD.tsv). /d2inlT threshold between 83 and 86 flips every dtor site at once.
- 0x00986830 BackAwayUpdate: HELD 730 v 733 (creature reload after LowerBound; see HELD.tsv). Arm-1 needs a named `CThingCreatureBase& target` local; dialogue layer BACKGROUND; `if (dist < 5.0f) {...} return true;` gives the `test ah,5 / jp` shape.
- 0x0062D190 EAUseProjectileWeaponThirdPerson: 493 v 492 (only `mov dl` v retail `mov al` for the AddMode mode ternary). Found:
  cross-row anonymous-namespace callee precedent 0x00807520 -> 0x00806990 (reloc_identity normalises `?A0x`), so the anonymous
  ctor 0x0062E9B0 is declared in the row's own `namespace {}`; slot 29 = CTCTargetingBase::GetPBestEnemyCreatureForAttack (twice;
  IS_THING_ALIVE<CThingCreatureBase*> 0x005C05C0); a named `bool free_to_use` for IsFreeToPerformAction (in the `&&` chain the
  temporary gets a dead entry flag store); global 0x01375751 = ?GUsePCProjectileWeaponThirdPersonAimingMode@NGlobalConsole@@3_NA
  (one PDB: Ego_d carved; read only at 0x0062D355); `CPlayer& view_player = *GetPlayer(..)` split; IsZTargetable inline (no _DECL).
  HELD. Deletion probes (advisor): cutting only `PeekTC(TCI_TARGETED,&targeted) && targeted->IsZTargetable()` makes the flag load
  `mov al`; cutting IS_THING_ALIVE(enemy) or the whole targeting block keeps dl/cl. Respellings of that part tried: inverted `if (!..||!..||!..) AddMode`,
  `targeted` in a nested scope under IS_THING_ALIVE, `(GetTargetingFlags() & 4)` for IsZTargetable: all dl. Next try for whoever reopens it:
  the TCI_TARGETED lookup through the non-const GetTC (0x0040F020, as sibling 0x0062AE50 does) — not tried because retail calls the const
  LowerBound 0x004365B0 there (same call target as the other PeekTCs).
- 0x0062CBB0 EATempWorldEventForWhateverYouWant: 671 v 673 (c5 = held/0062cbb0_best.cpp). Fixes that worked: the hero part as an
  `if (hero && !hero->IsDead()) { ... }` scope, not an early return (puts the markers vector in the ais vector's slot, [esp+20h], with pos
  at 2Ch); `DefinitionManager->GetDefGlobalIndexFromName` direct (PeekDefinitionManager() loads ecx before the argument push); a named
  `float radius` (retail fstp's it to the frame and pushes it from a register); the virtual at +0x7C is CTCPhysicsBase::ResetPosition (slot 31),
  not SetPosition (+0x78); the GFFloatRandom range constant is 0x3E4CCCCC = `1.0f - 0.8f` folded in float (0.2f is 0x3E4CCCCD).
  Global 0x013B83C4 (bss bool, read only here): GDummyBool (Ego_d carved ?GDummyBool@@3_NA) by layout after GDummyInt1 B8 / GDummyInt2 BC
  (landed) / GDummyInt3 C0; C4 v C5 unproven (C5 is the made-up ?g_bPhysicsStateFlagsEnabled@@3_NA, read at 0x006A6688 / 0x006AFBF0).
  Residue: retail `mov esi,[esi+60h]; mov edx,[esi]; lea eax,[esp+38h]; push eax; mov ecx,esi; call [edx+7Ch]`, ours loads ecx directly.
  Tried: physics in a named local, a named bool for GetNearbyWanderPosition, creature typed CThing*: identical bytes.
- 0x00985A60 MarriageCommentUpdate: HELD (752 v 752 length, 92 lines differ). Shared headers throughout (the landed sibling 0x00986510 is a
  local-model row and cannot be copied under strict headers). Found: the three PeekTCs use the materialised HasTC
  (FABLE_RETAIL_CTHING_HASTC_MATERIALISED: `shr; and cl,1; mov [esp+13h],cl`); the switch's source order is 1,3,2,4,5 (JUSTMARRIED, GOOD,
  BAD, HADCHILDREN, DIVORCED: retail code order) with "_ABOUT_HERO" appended after; the list end is hoisted (`cmp esi,[esp+20h]`);
  speak layer DIALOGUE_LAYER_MIDGROUND (push 1); the PlayAnimation args are BackAwayUpdate's (CSoundPair(), false, true, false, 0, 0) with
  ThingReactingTo by value; the tail is a DoNothing / PTCTalk->IsTalking wait (do-while gives the 752-byte length). Open: retail's zero
  register (none during the loop, ebp after) and its single bl exit without a larger frame.
  0x0062D190 extra probe: the one-argument PeekTC(&targeted) (via T::StatGetInterfaceType) also leaves the flag load in dl.

## Round summary (agent T1B3, 2026-12-08)
- Matched: 0. No row reached a vland grade, so batches/b1 has VERDICTS.tsv (all HELD), an empty rows.tsv and TABLE_CHANGES.tsv, and no
  payload.json / vland.log / T1B3_b1 oracle.
- Attempted and held with a recorded residue (5): 00eea240 FollowThread, 00986830 BackAwayUpdate, 0062d190 EAUseProjectileWeaponThirdPerson,
  0062cbb0 EATempWorldEventForWhateverYouWant, 00985a60 MarriageCommentUpdate. Best sources in held/.
- Re-held without an attempt (4): 0052ad00, 00d720e0, 0062b8e0 (the 0x004379A0 port was not run), 00e200b0.
- Not attempted (21): the large script rows; 0062a180 and 00d32630 surveyed only.
- Header opt-ins added: none ($A/HEADERS is empty; the NGlobalConsole.h opt-in is in held/ and HEADER_REQUESTS.tsv). Name fixes: none.
  Table changes: none. Pending table lines if rows are reopened: ?GUsePCProjectileWeaponThirdPersonAimingMode@NGlobalConsole@@3_NA 01375751,
  ?GDummyBool@@3_NA 013b83c4 (layout guess), the CThingMarker / CThingFilter_HasScriptName GetAllThings instance -> 0062e840.
