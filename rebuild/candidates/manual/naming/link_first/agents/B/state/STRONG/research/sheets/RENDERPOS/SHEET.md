# RENDERPOS: GetRenderPositionForThing of the CTCGraphicAppearance unit

## Names
- 004bbf00 ?GetRenderPositionForThing@?A0xf1fed120@@YI?AVC3DVector@@ABVCThing@@M@Z (right at HEAD). Sources: Ego_r.pdb and FableWin.pdb ?GetRenderPositionForThing@?A0xc76c19b4@@YI?AVC3DVector@@ABVCThing@@M@Z (global anonymous namespace, not NGraphicAppearance); seven landed callers bind it so.

## Rows to edit (3; symbols and opt-ins: rows.tsv)
- 004bd2e0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/RENDERPOS/src/004bd2e0.cpp): put the declaration of line 51 into the anonymous namespace.
- 004bc670 (draft, NOT compiled: /opt/fable_lane/sr/sheets/RENDERPOS/src/004bc670.cpp): move the declaration out of namespace NGraphicAppearance into the global anonymous namespace.
- 004bc800 (draft, NOT compiled: /opt/fable_lane/sr/sheets/RENDERPOS/src/004bc800.cpp): the same move.

## Settled: do not decide again
- The callee is file-local in retail (anonymous namespace). The /ALTERNATENAME generator binds an anonymous-namespace reference to the ONE defined symbol that is equal once the ?A0x hash is blanked, so the declaration only has to be right apart from the hash. A hash written in this sheet is a placeholder: tables take the hash of the compiled object.
- End state (a later kit, not this one): one compile unit in the B_GETEVENT_1 form. Rows: 004bbf00 (owner), 004bc4f0 004bc670 004bc800 004bd2e0 004c0560 004c08c0 004c0c80 004c1060 004c10e0 004c11f0. These rows model CTCGraphicAppearance and C3DMeshObject locally in several ways, so the unit needs one header model first.

## Read or inferred
- Read: the three edited rows and the binding table.
- Inferred: nothing; declaration-only edits.

STATUS: READY
