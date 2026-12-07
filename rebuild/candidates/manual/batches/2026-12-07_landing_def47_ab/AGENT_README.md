# runs/ab (DEF47): R46-2, 0x005F9BB2 respell + CTCInventoryAbilities::Copy 0x005F3DC6 port

Independent of every other run. No header change. Two rows:

| row | what | self |
|---|---|---|
| 0x005F9BB2 | `CVectorMap<long,EHeroAbility,CKeyPairCompareLess<long,EHeroAbility> >::operator=`, the implicit assignment through engine/CVectorMap.h (optimize("s"), unnamed-namespace use, the 0x004F914A form) | `??4CTavernTableDef@@QAEAAV0@ABV0@@Z` -> `??4?$CVectorMap@JW4EHeroAbility@@V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@@QAEAAV0@ABV0@@Z` |
| 0x005F3DC6 | `CTCInventoryAbilities::Copy`, full port onto engine/CTCInventoryAbilities.h (the ctor 0x005F3BCF's set + 0x005CDC1C's base / screen Copy set) | unchanged |

## Name (R46-2's premise corrected, RULINGS_NEEDED R47-1)
The ruled spelling **is** in a PDB name set: FableWin.pdb 0x01EB6AD2 (`ghidra_out/fablewin_pdb_names.tsv` line 40645;
`fablewin_obj_functions.tsv`: `debug\tc_inventory_abilities.obj`, S_GPROC32 `CVectorMap<long,enum EHeroAbility,CKeyPairCompareLess<long,enum
EHeroAbility> >::operator=`). Not in Ego_r or the Ego_d carved set: one PDB. Per the owner's 2026-11-30 rule ("One pdb, use the name but note
that it is one") it is used as proven with **no** descriptive_names line. The line R46-2 asked for is in `../../DESCRIPTIVE_NAMES_IF_RULED.tsv` in
case the coordinator still wants it.

## Shape
- The implicit operator= of the shared CVectorMap is exactly retail's 27 bytes under optimize("s") (vector operator= 0x005F9074 out of line,
  the empty Compare copies nothing, Dirty through al). FABLE_RETAIL_CVECTORMAP_ASSIGN / _ASSIGN_OUTOFLINE are not used.
- Copy matched on the first compile: the screen base through a pointer conversion inside the branch (null-checked `neg ; sbb ; and`), the
  three member assignments out of line, Initialised last.

## Tables
- TABLE_CHANGES: 5 deletes (the made-up binders `??4CAbilityButtonMap@@`, `??4CAbilityEntryVector@@`, `?Copy@CInventoryScreenBase@@`, the
  last stale `?Copy@CTCInventoryBase@@UAEXPBU1@@Z` at 0x005BFB96, all witness 005f3dc6; `?AssignBase_005f9074@BaseDef@@`, witness 005f9bb2) and
  3 adds: the targets' own selves, as the witness derive gives them. No other landed source names the four made-up classes' operator= / Copy.
- relabel: 0x005F9BB2 -> `CVectorMap<long,EHeroAbility,CKeyPairCompareLess<long,EHeroAbility> >` / `operator=` (0x005FA47D's module spelling).
- T3_PULL (no header): nf374 0x005F9BB2 (holds this row) and nf374 0x005F9074 (the same NF374 binder respell: its stand-in binder is deleted here).
- `??4CTavernTableDef@@` stays the self of 0x00485125 / 0x004853BD (not touched; no tracker move there).

## Gates
- Grades (evidence/GRADES.txt): both RELOCATION_MATCH PASS non-strict and strict headers + strict leaf. HEAD: both fail strict
  (SHARED_HEADER_AVAILABLE). 0x005F9BB2 warns STANDIN_LEAF until relabel.tsv is applied (catalog name CTavernTableDef::operator=).
- relsym 0 problems; ppcheck same; pk_all: 005f3dc6's gained `??4?$CVectorMap@J..` copy is EQ (0x005F9BB2); both objects gain the NOADDR
  `??4?$CArray@U?$pair@JW4EHeroAbility@@..` pick-any (inlined in retail; a note under land_check post 5).
- R41-1 census (evidence/CENSUS.txt): 117 landed sources naming CTCInventoryAbilities.h or this CVectorMap: none defines or references either
  spelling at HEAD. R52-1: link.exe over the two objects, both orders, 0 LNK2005.
- Tracker (trkrun.sh ab ab): exactly the 5 moves in EXPECTED_MOVES.tsv.
- Witness stage (gen/wit.sh: witness501s pre / one / derive / control on the trkrun sandbox; a copy whose only change is the root path,
  evidence only): 2 rows RELOCATION_MATCH, control 3 of 3 table lines reproduced, 0 missing pairs once the 3 adds are in.
- land_check pre (stock): stops only at the missing DEF47 claim line; lcrest (REL=nf374, simulating the T3 pull) PASSes.

## Tests
HEAD's two tests are kept unchanged (standalone; the manifest PassPattern of 0x005F9BB2 is `TAVERN_ASSIGN_OK`, so a new test would need a
catalog edit). FLAGS F47-1.
