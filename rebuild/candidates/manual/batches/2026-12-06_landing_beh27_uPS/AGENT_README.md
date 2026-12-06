# runs/uPS (agent BEH27, 2026-12-06): 0x0083D940 CThingPhysicalSwitch::SerialiseGameState (closes T3 nf310 line 1021)

Worktree HEAD a97a0180b1. Grade: vland strict headers + strict leaf, `--recheck-landed`, HOVL = `HEADERS/`. `logs/vland_new.log`: RELOCATION_MATCH,
test PASS (HEAD's test and registered PassPattern, unchanged), 0 WARN.

| address | role | old self | new self | grade |
|---|---|---|---|---|
| 0x0083D940 | slot 3 (respell + port) | made-up `?SerialiseGameState@CThingPhysicalSwitch@@QAE_NPAVCPersistContext@@@Z` | `?SerialiseGameState@CThingPhysicalSwitch@@UAE_NAAVCPersistContext@@@Z` (Ego_r + FableWin, public virtual) | RELOCATION_MATCH |

Port as the landed 0x0083C230 CThingSwitch::SerialiseGameState (landing beh26_uSW): `if (CThingPhysical::SerialiseGameState(context)) { if
(!context.IsSaving()) Triggered = false; context.Transfer("TriggerableObjectScriptName", TriggerableObjectScriptName); return true; } return false;`,
EQ 71 on the first trial.

Checks: relocation symbols (`logs/relocs.txt`): ?SerialiseGameState@CThingPhysical@@UAE_NAAVCPersistContext@@@Z (0x006A5AF0 self), the string literal,
??$Transfer@VCCharString@@@CPersistContext@@QAEXPBDAAVCCharString@@@Z (0x00411010; Ego_r + FableWin; the spelling 0x0083C230 / 0x00837CE0 already bind
while 0x00411010's self is still the non-template ?Transfer@CPersistContext@@QAEXPBDAAVCCharString@@@Z: held scope-2 item, HELD.tsv). pk_all 0 NEQ
(`PK_post.tsv`). No ??_7 emitted (no vtgate2 subject). NF532-4: the new self is no other address's self / binding / Leaf. land_check pre: the claim
copy stops only on the claim line; the no-claim copy PASS (`logs/REPORT_pre_noclaim.md`). holds: no T3 line names 0x0083D940 in its address column.

Header: engine/CThingPhysicalSwitch.h (CThing family, mine; not in BRIEF_DEF21's set): new add-only `FABLE_RETAIL_CTHINGPHYSICALSWITCH_SERIALISE` (the
public virtual; access left public as every block there leaves it). hdrcheck2 (`logs/hdrcheck2.txt`): default and every existing macro =same; the
new macro DIFF by design. Includer proof (`logs/ppid.txt`): 17 includers, 17 SAME.

Tables: none (no reloc_bindings line has witness 0x0083D940). EXPECTED_MOVES (trksim2): 0x0083D940 agree_unverified -> agree_pdb.

T3: nf310 line 1021 (0x006A5AF0): this was its last binder still declared non-virtual with CPersistContext* (0x0083C230 landed in beh26_uSW,
0x00837CE0 earlier); with this run every binder named in its reason column binds the PDB virtual (binds.py 006a5af0: only
?SerialiseGameState@CThingPhysical@@UAE_NAAVCPersistContext@@@Z, self + binder 0x006628E0 + landed leaf; 0x00837CE0's self is its PDB virtual). Closing the
line is the coordinator's call.
