# runs/pca -- 0x008B7F80 CCreatureAction_PlayCombatAnimation 4-argument ctor respell (land1123nf297; agent BEH6, 2026-12-06; wt_BEH6 1d6ab4d391)

- Self `??0CCreatureAction_PlayCombatAnimation@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABVCCharString@@_N@Z` (stand-in) ->
  `??0CCreatureAction_PlayCombatAnimation@@QAE@AAVCThingCreatureBase@@0ABVCCharString@@_N@Z` (Ego_r.pdb 0x008F0D10 + FableWin.pdb): owner and target are
  both `CThingCreatureBase&` (the `0` back-reference).
- The base call passes the target as the `CThing&` of 0x00857F30's PDB spelling `??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z`
  (Ego_r 0x00838C40 + FableWin; table line already present, witness 0x00906380: a duplicate pair, no table change). That needs the real
  CThingCreatureBase -> CThing conversion (nf297's blocker: the old model forward-declared both), so engine/CThing.h + engine/CThingCreatureBase.h come in
  with the retail macro set of the landed 0x00986060 (CTHING / CTHINGPHYSICAL / CTHINGGAMEOBJECT / CTHINGCREATUREBASE), and engine/CSoundPair.h /
  fable_string.h replace the local CSoundPair / CCharString. The action classes stay row-local (v00 model, as HEAD and the sibling 0x008B7FF0); a port onto the retail branch of
  engine/CCreatureAction_PlayCombatAnimation.h was not probed (DEBT: port_onto_header, vftable 0x0127A604 to be checked then).
- Callers (E8 scan, every landed one opened): 0x00909520 / 0x009352C0 (row-local) and 0x00974AA0 / 0x00975BB0 (the header) already declare the PDB
  reference spelling; 0x009092C0 / 0x009093F0 (CRetailString) and 0x009091D0 (pointer + long) are the nf297 T3 remainder.
- Old-spelling census: no landed source declares the 4-argument pointer ctor with a bool (0x0095B680 / 0x0092AFE0 / 0x008B7FF0 are the 3-argument
  0x008B7FF0; 0x009091D0 is the `J` variant, T3); the old self spelling has no table line. The tracker record narrows 4 -> 3 spellings (stays
  split_fixable: the CRetailString variant of 0x009092C0 and the J variant of 0x009091D0 remain, nf297 "Left (T3)").
- Holds: T3_PORT_QUEUE nf297 (line 359) names 0x008B7F80; this run is its "done-partial" remainder for the self (T3_PULL.tsv). land_check pre FAIL at holds.
- Unblocks BackAwayUpdate 0x00986830 (not authored here; see NOTES).
