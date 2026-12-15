# PLAN3 kit K01b: table truth from the 3d3ab88ad4 census, 1 never-recorded vftable binding and 3 re-witnessed lines (table only)

Built by the coordinator from the census delta at 3d3ab88ad4 (`pending/2026-12-15_naming_census`, refreshed at 1b4593eee4), with the same
method as K01 (`$S/k01b/build.sh` is K01's build with the paths changed). No source, header, test or catalog changes.

## Lines (`TABLE_CHANGES.tsv`)
- **add** `??_7?$CPersistContext_TransferableComponent@VCDefIndex@@@@6B@` at 0x01253F18, witness 0x005CC1E8. A landed object binds this
  vftable spelling but the table has no line for the address. The tracker moves it from not recorded to agree_pdb.
- **rewitness**: three lines whose witness no longer binds the symbol move to a landed row that does:
  - `?FrameEnd@CEnginePrimitiveManager@@UAEXXZ` 0x00BACDA0: 0x00B33B50 -> 0x00B47980
  - `??$Transfer@W4EHeroTrainingStatus@@@CPersistContext@@...` 0x00580371: 0x00580371 -> 0x005806C4
  - `?ReadFromParserAsBool@CGenericVarRef@@...` 0x00A63DB0: 0x00A63DB0 -> 0x00A63FC0

## Held (`HELD.tsv`, 8 lines)
- Two `?A0x` sort spellings (0x00979870, 0x0097B660): the census hash comes from its build path (GOTCHAS 501 / 756; EXTRA_RULES
  2026-12-15, anonymous-namespace leaves). They wait for tools02f's normalisation and the exe RTTI / PDB hash.
- Six adds that would only add a spelling to an address whose status does not move: 0x00431061, 0x00436AC0, 0x0099EC30 (two lines),
  0x00A4EF90 and 0x00C21E20. The shared gate's step 8 refuses those. They go with the family kit for each address; five of them were already
  held by K01.

## Tracker (`EXPECTED_MOVES.tsv`)
One move: 0x01253F18, not recorded -> agree_pdb. No address changes its spelling count. Multi-target symbols: 45 before and 45 after.

## Gates
The shared kit gate (stub `land_check.sh`): the table applies with no misses and no new multi-target symbol; the residual-binder census;
tracker moves == `EXPECTED_MOVES.tsv`. No row is compiled.

## Landing
Independent of the other kits.
