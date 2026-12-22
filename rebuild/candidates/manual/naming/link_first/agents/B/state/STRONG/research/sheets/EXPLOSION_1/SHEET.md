# EXPLOSION_1: GetExplosionEffectInterpolate of the CTCDExplosion unit

## Names
- 0080c190 ?GetExplosionEffectInterpolate@?A0x6d5bfad3@@YIMABVCExplosionDef@@M@Z (right at HEAD). Sources: Ego_r.pdb (anonymous namespace, const CExplosionDef&, float); landed caller 0080d300 declares and defines it so.

## Rows to edit (1; symbols and opt-ins: rows.tsv)
- 0080d0b0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/EXPLOSION_1/src/0080d0b0.cpp): the invented member CExplosionDef::GetEmitterSpacing goes; declare the file-local free function and call it with *PExplosionDef.

## Settled: do not decide again
- The callee is file-local in retail (anonymous namespace). The /ALTERNATENAME generator binds an anonymous-namespace reference to the ONE defined symbol that is equal once the ?A0x hash is blanked, so the declaration only has to be right apart from the hash. A hash written in this sheet is a placeholder: tables take the hash of the compiled object.
- grep the header comment of 0080d0b0 for GetEmitterSpacing and respell it there too.
- End state (a later kit, not this one): one compile unit in the B_GETEVENT_1 form. Rows: 0080c190 (owner), 0080d0b0, 0080d300, and with sheet EXPLOSION_2 also 0080c590 0080d750 0080e2f0 0080e530 0080e5d0 0080ebe0.

## Read or inferred
- Read: the three sources.
- Inferred: nothing.

STATUS: READY
