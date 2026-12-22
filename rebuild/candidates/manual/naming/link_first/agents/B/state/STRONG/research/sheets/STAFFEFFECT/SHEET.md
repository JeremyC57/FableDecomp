# STAFFEFFECT: AttachEffectToStaff

## Names
- 008c9a40 ?AttachEffectToStaff@?A0x6299766f@@YIPAVCThing@@AAVCThingCreatureBase@@ABVCCharString@@@Z (right at HEAD). Sources: Ego_r.pdb (anonymous namespace, CThingCreatureBase&); landed caller 008c9ba0 binds it so.

## Rows to edit (1; symbols and opt-ins: rows.tsv)
- 008c9c80 (draft, NOT compiled: /opt/fable_lane/sr/sheets/STAFFEFFECT/src/008c9c80.cpp): put the declaration (line 18) into the anonymous namespace with CThingCreatureBase& and dereference the argument at the call (line 51).

## Settled: do not decide again
- The callee is file-local in retail (anonymous namespace). The /ALTERNATENAME generator binds an anonymous-namespace reference to the ONE defined symbol that is equal once the ?A0x hash is blanked, so the declaration only has to be right apart from the hash. A hash written in this sheet is a placeholder: tables take the hash of the compiled object.
- 008c9a40 is only a definer row (other name) in sheet GETSUBDEF_CENTITYSOUNDDEF: no overlap.
- End state (a later kit, not this one): one compile unit in the B_GETEVENT_1 form. Rows: 008c9a40 (owner), 008c9ba0, 008c9c80.

## Read or inferred
- Read: 008c9c80, binders.
- Inferred: nothing.

STATUS: READY
