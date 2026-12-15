# Advisor kit t03: callee-identity audit (RULINGS A3.3), one name at two addresses and two names at one address

An audit only: no tree change, no gate. Retail has no ICF (identical-code folding), so a function symbol bound at two retail
addresses, or two function names on one address, means a model names the wrong function. The exceptions are per-TU names (`_$E`,
`?$S`, `?A0x`, static data with storage class 3) and stand-ins. Every verdict cites two sources. Retail body facts were read from
Fable.exe with llvm-objdump; the exe is not committed.

## Files
- `CALLEE_IDENTITY_AUDIT.tsv` (82 lines): every never-recorded census line whose symbol the table, or a landed self, already binds at
  another address. Built by `tools/mk_audit.py` from t02's AUDIT.tsv; the rules, in order, are in its docstring.
- `TWO_NAMES_ONE_ADDRESS.tsv` (13 lines): the lines t01 holds as `two_names_one_address`. Both names are PDB names, or both are made-up
  members of one class, at one retail address. Built by `tools/mk_twonames.py` from t01's HELD.tsv.

## Verdict counts
CALLEE_IDENTITY_AUDIT.tsv (82):

| verdict | lines | fix |
|---|---|---|
| WITNESS_WRONG | 8 | t04 (2), t05 (2), t06 (1); placeholder rework 0x00918150 (??1CCharString); respell 0x00C52E40 / 0x00785B40 (__aulldiv / __aullrem are the signed __alldiv / __allrem) |
| WITNESS_WRONG_RTTI | 9 | respell or port the witness onto the class retail RTTI places at that vftable |
| WITNESS_WRONG_SELF | 4 | respell the witness onto the landed (PDB) self of the callee |
| DUPLICATE_SELF | 11 | two landed rows grade one self; decide by PDB neighbour order, then respell |
| STANDIN | 21 | placeholder queue: a made-up spelling reused for two functions |
| OPEN | 13 | evidence column says what was checked |
| OPEN_STD | 13 | STLport / SDK instance at two addresses; decide the instance from the callers' element types (GOTCHAS R6) |
| PER_TU | 3 | g_XAxis / g_YAxis / g_ZAxis: per-TU statics, t02's linkage class |

TWO_NAMES_ONE_ADDRESS.tsv (13):

| verdict | lines | which |
|---|---|---|
| WITNESS_WRONG | 8 | SetLoopEnd / SetLoopStart (built: **t07**); AlertToPlayer at 0x00842270 (RTTI: ShowFear); PickUpJug at 0x0084C9A0 (RTTI: PickUpThingAtTable); IsPlayerExtendedLineOfSight at 0x00744830 (PDB order + landed selves); GetNoMaps at 0x004FB470 (stride 0x58 = sizeof(CRegion): GetRegionCount); PeekPSimDefinition (PDB spells the const instance); Find at 0x00C21E20 (FindInChildThenSelf; class still open) |
| SELF_AND_WITNESS_WRONG | 1 | 0x009AD2E0 is ?GetPDefClassInfo@CDefinitionManager@@IBE... by Ego_r order and the body; the landed self (FindFactionBySymbolName) and FindClassInfo / GetClassInfo are made up |
| STANDIN | 2 | CopyCtor / CopyFrom at 0x0099EC30 = the PDB copy constructor ??0CCharString@@QAE@ABV0@@Z |
| OPEN | 2 | 0x00A4EF90 (GetAllEventNames is a one-source candidate), 0x00431061 TransferBinary |

SetLoopEnd / SetLoopStart: 0x00C1BB80 / 0x00C1BBA0 hand their argument to 0x00C1BA20, whose `fld dword ptr [esp+4]` makes it a float.
ApplyTo 0x00C20580 and FillPlayParameters 0x00C35770 call them SetMinDist / SetMaxDist. 0x00C2E2B0 pushes its record's +0x24 / +0x28
raw, which is VC7.1's float pass. So the verdict is float (M), not unsigned (I), and t07 respells 0x00C2E2B0 onto the shared headers
with equal bytes.

## Respell kits built from this audit
t04 (0x00A66C20), t05 (0x00AEB2D0), t06 (0x00994780), t07 (0x00C2E2B0). Each is a pass 33 respell kit (g62's land_check.sh plus 7c
rename equality, last line `<KIT>_GATES_PASS`). The other WITNESS_WRONG fixes above are listed, not built (see the hand-back for why).
