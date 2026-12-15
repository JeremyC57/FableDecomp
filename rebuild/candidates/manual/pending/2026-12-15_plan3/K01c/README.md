# PLAN3 kit K01c: table truth from the d7a0bc1bca census, 8 re-witnessed constructor lines and 5 retired descriptive names (tables only)

Built by the coordinator from the census delta at d7a0bc1bca, with the same method as K01 and K01b (`$S/k01c/build.sh`). No source, header,
test or catalog changes.

## TABLE_CHANGES.tsv: 8 rewitness lines
The self spellings V01 gave the eight NCreatureMode constructors (0x0073F170, 0x0073F310, 0x0073F720, 0x0073FA60, 0x00740DD0,
0x00741110, 0x007414C0, 0x00741660) were witnessed by the constructor rows themselves. Those rows' objects define the symbol and do not
bind it. The lines move to the Alloc factory rows that call each constructor (0x00742550 to 0x00742C80), which do bind it.

## DESCRIPTIVE.tsv: 5 deletes
Each of these addresses now agrees with a PDB self, but its `one-source:caller-binding` descriptive line still spells the old name. That
includes the line V01 left behind at 0x004C6FB0.

| address | descriptive line | self now |
|---|---|---|
| 0x004C6FB0 | `??0CMessageBase@@QAE@XZ` | `??0CMessageBase@NTCMessages@@QAE@XZ` |
| 0x007F6D70 | `??0CThingFilter_IsValidAttackTargetForCreature@@..` | the anonymous-namespace class |
| 0x00805920 | `??RCTargetPointFilter_FurtherFromPosThan@@..` | the anonymous-namespace class |
| 0x009C4330 | `??0CActiveFile@@QAE@ABUCFileInfoPointer@@@Z` | `??0CActiveFile@CFileInstaller@@..` |
| 0x009E9F90 | `?Set@C@@QAEXXZ` | `?SetToDisplayText@NProgressDisplay@@YIX_N@Z` |

`logs/DESCRIPTIVE_CANDIDATES.tsv` lists every descriptive line whose symbol differs from its address's self, with `?A0x` hashes
normalised. Three are not deleted here. 0x00C20370, 0x00C1BB80 and 0x00C1BBA0 are `style` names that conflict with placeholder-looking
selves, such as `?TreeInsert_A@@YIXPAUSelf@@HPAX@Z`, at split_unknown addresses. They are identity items for N1's naming families.

## Held (HELD.tsv, 8 lines)
- Two `?A0x` sort spellings whose hash comes from the census build path.
- Six adds that would only add a spelling to an address whose status does not move: 0x00431061, 0x00436AC0, 0x0099EC30 (two lines),
  0x00A4EF90 and 0x00C21E20. K01 and K01b held the same lines; they go with the family kit for each address.

## Tracker
0 status moves, and no address changes its spelling count. Multi-target symbols are 45 before and 45 after.

## Landing
Independent of the other kits.
