# PB1_HDRHOME_1: Four self rows take the PDB spellings their landed callers already bind, emitting the shared headers' inline or template bodies as the pick-any COMDATs, and one binder moves onto the shared CActionInputControl header

PB1 link-first hand kit (PDB-named rows, groups 1-2). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/PB1_HDRHOME_1.tsv`, `logs/edits.patch`). Built at df928a409f. Gated at df928a409f: `KIT_PB1_HDRHOME_1_GATES_PASS` (`logs/land_check.log`).

**Rows (5).** 0x0040ED10 `?GetDirection@CActionInputControl@@QBE?AW4EActionDirection@1@XZ` (was `?GetDirection@CActionInputControl@@QBEJXZ`), 0x0066C6A0 `?GetRegionMapExtents@CRegionMinimap@@QBEXAAVC2DCoordI@@AAVC2DExtentsI@@@Z` (was `?GetRegionMapExtents@CRegionMinimap_GetRegionMapExtents@@QBEXAAUC2DVectorI@@AAVC2DExtentsI@@@Z`), 0x006AFCB0 `?GetMapwhoPosition@CTCPhysicsBase@@QBE?AVC3DVector@@XZ` (was `?GetMapwhoPosition@CTCPhysicsBase_Methods@@QAE?AVC3DVector@@XZ`), 0x007449B0 `?SetAsDirectlyAwareOfPerceivedThing@CTCPerceiveThing@@QAEXXZ` (was `?SetAsDirectlyAwareOfPerceivedThing@CTCPerceiveThing_Methods@@QAEXXZ`); binder 0x00557CA0 (self unchanged): its call to 0x0040ED10 moves from the made-up global-enum spelling to the PDB nested-enum spelling through engine/CActionInputControl.h.

**Headers.** none. Each row emits an existing shared-header body: an inline member through an address-of scaffolding helper (rule-3 inline + address-of home, approved at scale) or a member template through an explicit instantiation (not rule 3). 0x00557CA0 replaces its row-local CActionInputControl model with engine/CActionInputControl.h.

**Recipe (HDRHOME).** For each row, the 12-19 link probe named an object holding a pick-any copy of the row's PDB spelling. That owner was compiled at HEAD: its copy grades EQ to retail at the row's address. The row now takes the same shared-header opt-ins (greedily pruned) and emits that body, so its COMDAT is comdat_cmp IDENTICAL to the owner's copy (checked per row: 0x00407CD0, 0x00435530, 0x00488620, 0x0066C7B0, 0x006B0B30, 0x00744B50). Each row grades MATCH / RELOCATION_MATCH in a HEAD probe and gains no NEQ copy.
**Home changes (rule 3, inline + address-of form).** 0x0040ED10 CActionInputControl::GetDirection, 0x0066C6A0 CRegionMinimap::GetRegionMapExtents, 0x006AFCB0 CTCPhysicsBase::GetMapwhoPosition, 0x007449B0 CTCPerceiveThing::SetAsDirectlyAwareOfPerceivedThing: each row now emits the shared header's inline body as a pick-any COMDAT through a file-local address-of helper; copies retired: none (every other copy is identical pick-any).
**Divergence (main's ruling (a)).** Ego_r C13 line records put the body of 0x0066C6A0 in mini_map_region.cpp, of 0x006AFCB0 in tc_physics_base.cpp and of 0x007449B0 in tc_perceive_thing.cpp; this tree's shared headers define them inline, so the home is pick-any (identical copies).
**Held from this kit (gate 3c, residue to main):** 0x004364C0 (its object also emits CFadeInFadeOutBase::GetFadeInOutAlpha, whose home 0x004348D0 is NODUPLICATES: LNK2005) and 0x0048BC40 (CThing::IsIncludedInThingScans: the pick-any copies in 0x0064DD9A, 0x00659800 and 0x0065F744 differ).
**Binders left on other spellings (unchanged, unresolved at HEAD):** 0x00744D00's ?SetAsDirectlyAwareOfPerceivedThing@CTCPerceiveAlert@@ of 0x007449B0. **Held:** 0x004AB8B0 (gate 3d: 0x006E7820's row-local template still defines the old non-const spelling; it gets its own kit with that model respelt).
**Tests unchanged.** The behaviour tests carry self-contained models.

**Link items cleared (4).** wrong bindings fixed (each caller bound a non-row pick-any copy of the PDB spelling; the target row now defines it): 0x0040ED10, 0x0066C6A0, 0x006AFCB0, 0x007449B0; 0x006AFCB0's old stand-in spelling loses one of its two definers (group-1 collision cleared, 0x004CB6E0 keeps it). 0x007449B0 also stops binding a made-up spelling of 0x00744730.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (3).** 0040ed10 split_fixable -> agree_pdb; 0066c6a0 split_fixable -> agree_pdb; 006afcb0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Four self rows take the PDB spellings their landed callers already bind, emitting the shared headers' inline or template bodies as the pick-any COMDATs, and one binder moves onto the shared CActionInputControl header, 5 rows, 3 tracker moves (PB1 kit PB1_HDRHOME_1)`
- Body: `Four functions (action-input direction, the region minimap extents, the map-who position, direct awareness of a perceived thing) take their PDB names and emit the shared headers' bodies their callers already use; the key redefiner moves onto the shared action-input header. Built at df928a409f: 3 tracker moves expected (EXPECTED_MOVES.tsv).`
