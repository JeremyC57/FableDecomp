# UPDATETIME: GetUpdateTimeForThing of the trap unit

## Names
- 00787c62 ?GetUpdateTimeForThing@?A0xbacf6676@@YIMABVCThing@@ABVCWorld@@@Z (right at HEAD). Sources: Ego_r.pdb ?GetUpdateTimeForThing@?A0xedf0dd2a@@YIMABVCThing@@ABVCWorld@@@Z; the landed caller 00788555 declares it so.

## Rows to edit (1; symbols and opt-ins: rows.tsv)
- 007888b4 (draft, NOT compiled: /opt/fable_lane/sr/sheets/UPDATETIME/src/007888b4.cpp): declare the callee in the anonymous namespace with its reference parameters; pass *thing and GetWorld().

## Settled: do not decide again
- The callee is file-local in retail (anonymous namespace). The /ALTERNATENAME generator binds an anonymous-namespace reference to the ONE defined symbol that is equal once the ?A0x hash is blanked, so the declaration only has to be right apart from the hash. A hash written in this sheet is a placeholder: tables take the hash of the compiled object.
- End state (a later kit, not this one): one compile unit in the B_GETEVENT_1 form. Rows: 00787c62 (owner) with 00788555 and 007888b4; the donors are CTCMeleeTrap::UpdateAnimation and CTCTrapBase::FrameUpdate, all size mode.

## Read or inferred
- Read: all three sources.
- Inferred: nothing; reference and pointer give the same push.

STATUS: READY
