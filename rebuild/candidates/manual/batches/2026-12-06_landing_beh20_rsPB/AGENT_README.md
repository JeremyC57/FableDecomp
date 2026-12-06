# runs/rsPB (agent BEH20): CThingPhysical cascade B, Save (slot 2) public -> protected with its binder (PRIORITY beh20)
**Status: READY** (strict headers + strict leaf, 2 RELOCATION_MATCH, tests PASS; pk 0 NEQ; no ??_7 emitted; land_check pre: claim-only FAIL,
no-claim copy PASS). Closes no T3 line. Found by this cascade's probe (not in the brief's list): with the overrides declared, ??_7CThingPhysical
slot 2 emits the PDB `?Save@CThingPhysical@@MAEXAAVCCharString@@@Z` (Ego_r 0x00683BD0 + FableWin 0x01F1FE70: protected), but HEAD's self and its
one binder spell it public (UAE), so vtgate2 rejected the slot. Lands before rsPC.

| address | change |
|---|---|
| 0x006A4BA0 CThingPhysical::Save | local model -> engine/CThingPhysical.h (retail offsets now in the header) with the existing `FABLE_RETAIL_CTHINGPHYSICAL_SAVE_CALLED` (protected virtual); self UAE -> MAE. CThing::Save through `FABLE_RETAIL_CTHING_ORIGINAL_SAVE` (BEH14's staged CThing.h hunk from rsC, carried here; it lands with this run if rsC has not), GF*ToCharString through engine/fable_script_text.h. EQ 322. |
| 0x0083BF90 CThingSwitch::Save (binder) | local model -> engine/CThingSwitch.h (retail +0xD0.. members, sizeof 0xE8) + new add-only `FABLE_RETAIL_CTHINGSWITCH_SAVE` (Ego_r 0x0082D040 + FableWin 0x027F9780 ?Save@CThingSwitch@@UAEXAAVCCharString@@@Z, public); the base call binds the MAE spelling. Self unchanged. EQ 584 (= HEAD's object). TABLE_CHANGES `replace` UAE -> MAE (target 006a4ba0, witness 0083bf90). |

- Headers (logs/*.diff): CThing.h = HEAD + the ORIGINAL_SAVE hunk (6 lines, BEH14 / rsC text, nothing defines it today); CThingSwitch.h = HEAD +
  the new `_SAVE` block. Includer proof 5026 SAME / 1 DIFF, the DIFF being __FILE__ only (CThing.h line 58 GFAssert names the overlay path; no line
  moves) (logs/incproof.txt). hdrcheck2 logs/hdrcheck2.txt. CThingSwitch.h's size assert is FABLE_STATIC_ASSERT_AT (pinned).
- Tracker (trksim with TABLE_CHANGES): 006a4ba0 agree_unverified -> agree_pdb.
