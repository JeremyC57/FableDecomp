# Landing c32x_z1 (2026-12-11): 0x009C7900 / 0x009C5B60 respelt to their ??_G deleting destructors, constructor 0x009C5890 trimmed (in place)

Agent C32X (Codex pass 32 return, unit RESPELL:009c7900+009c5b60, raised by run v1n), coordinator account A, landing group C32XK (session_kit
run_template: land_check pre / land / post), with in-place unit `c32x_z2` in one commit. Agent README: AGENT_README.md.

## Rows (in place; RESULTS.c32w is the agent's grade table)

| address | old self | new self | HEAD strict | new strict | new plain | test |
|---|---|---|---|---|---|---|
| 0x009C7900 | `?ScalarDeletingDestructor@CFileInstaller@@QAEPAXI@Z` (stand-in) | `??_GCFileInstaller@@UAEPAXI@Z` | HEADER_POLICY | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x009C5B60 | `??_GCTBaseSingleton@@UAEPAXI@Z` (unparameterized) | `??_G?$CTBaseSingleton@VCFileInstaller@@@@UAEPAXI@Z` | HEADER_POLICY | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x009C5890 | `??0CFileInstaller@@QAE@XZ` | same | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |

0x009C7900 is now a thin row that includes the constructor row 0x009C5890 (Option S, the 0x00838740 form): VC7.1 emits the ??_G beside the
vtable in the TU that stores the vptr. 0x009C5B60 uses the shared CTBaseSingleton.h with a TU-internal derived struct built by placement new.
0x009C5890 gets two TU defines and no body change; they drop a 30-byte ??_G copy that called an undefined destructor and a 56-byte list-clear
copy that pk_all read NEQ against retail (HEAD had 1 NEQ, now 0). Catalog: 0x009C7900 relabelled per NF424. Both PDB sets (Ego_r + FableWin)
spell both new selves. HEAD strict was HEADER_POLICY on two rows (the local models), unchanged from HEAD at pre, so the C32 results check took
it with ALLOW_HEAD_POLICY.

## Coordinator's checks (land_check reports)
- screen ($L/z1): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32XK done; no T3 line, live lock or open claim names any of the 3 rows
- results: RESULTS.tsv has one header and one line per row (3)
- stale: orig/ equals HEAD (6 files); head/payload.json equals a fresh payload for all 3 rows
- stale: HEAD graded into headwd/ and pk_all run on all 3 HEAD objects (pk_head_<addr>.tsv)
- lander: 3 landed, 0 held; multi-target lines 20 -> 20
- re-witness (slot reader, 3 rows): rows with a missing pair 1 of 3; control 3 of 3 table lines reproduced (0 through a slot), 0 not
- pk_all --leaf: FAIL as run, 11 findings, all one symbol: 0x009C7900's object gains the pick-any `??_GCCharString@@QAEPAXI@Z` (EQ_AMBIG; 30 B,
  EQ at nine landed addresses, NEQ against the 28-B /Os copies at 0x004509F8 / 0x00CD22A4). **Waived by identity (NF532-4):** the thin row is
  the constructor's TU, and the landed 0x009C5890 object carries the same copy at HEAD and now; symeq gives one sha1 for all three
  (SYMEQ_CCharString_G.txt). The pk and witness stages run together, so the coordinator re-ran the witness stage alone: PASS (line above).
- (group) tracker: FAIL as run, "3 moves, 0 unexpected, 2 missing". The two missing lines (0x009C5170 and the vftable 0x0129B414, `-` ->
  agree_pdb) came from the agent's simulation on a851b52337; both moves already happened when v1n landed (6ce66c46a2). Re-run against the
  same base.json with them dropped: **OK, exactly the 3 expected moves** (0x009C5B60 agree_std -> agree_pdb, 0x009C7900 rtti_identified ->
  agree_pdb, 0x004BFFC0 split_fixable -> agree_pdb); logs/REPORT_post_tracker_rerun.md.

## Debt
None beyond the identity waiver above.
