# TARGETRANGE: GetTargetingRangeForTargetType of the player-targeting unit

## Names
- 008028d0 ?GetTargetingRangeForTargetType@?A0xcb98fbf2@@YIMKABVCTargetingDef@@ABVCThing@@PBV3@@Z (right at HEAD). Sources: Ego_r.pdb 0x007FD8C0 and FableWin.pdb ?GetTargetingRangeForTargetType@?A0x58ed6966@@YIMKABVCTargetingDef@@ABVCThing@@PBV3@@Z.

## Rows to edit (1; symbols and opt-ins: rows.tsv)
- 00802d10: no text change. Its wrong (global) declaration is line 10 of engine/NPlayerTargeting.h: wrap that line in "namespace { }" and rebuild the row.

## Settled: do not decide again
- The callee is file-local in retail (anonymous namespace). The /ALTERNATENAME generator binds an anonymous-namespace reference to the ONE defined symbol that is equal once the ?A0x hash is blanked, so the declaration only has to be right apart from the hash. A hash written in this sheet is a placeholder: tables take the hash of the compiled object.
- The declaration sits under FABLE_RETAIL_TARGET_RANGE_COMPONENT_MAP_PASS30, which only 00802d10 defines at HEAD; the recipe of 008039a0 (sheet targeting) defines it too, so this one header line settles both rows. Tell the kit that builds sheet targeting; whichever kit lands first carries the header line. No new opt-in: the old line is simply wrong.
- End state (a later kit, not this one): one compile unit in the B_GETEVENT_1 form. Rows: 008028d0 (owner), 00802b60, 00802d10, 008039a0; the owner has 00802890 as its own second body, clear that first.

## Read or inferred
- Read: header, 00802d10, 00802b60, head of the home.
- Inferred: nothing.

STATUS: READY
