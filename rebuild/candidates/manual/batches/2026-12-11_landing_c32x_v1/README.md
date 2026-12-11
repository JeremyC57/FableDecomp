# Landing c32x_v1 (2026-12-11): 0x009C6CC0 respelt to std::_List_base<CCountedPointer<const CFileInstaller::CFileInfo> >::clear (in place)

Agent C32X (Codex pass 32 return), coordinator account A, landing group C32XH (session_kit run_template: land_check pre / land / post), with new
row `c32x_v1n` (0x009C5170 CFileInstaller::~CFileInstaller, which calls it at 0x009C52AF and 0x009C52C8) in one commit. Agent README: AGENT_README.md.

## Row (in place)

| address | old leaf | new leaf | HEAD strict | new strict | new plain | test |
|---|---|---|---|---|---|---|
| 0x009C6CC0 | `?clear@CRetailList_CountedPointer@@QAEXXZ` (invented, local class models) | `?clear@?$_List_base@V?$CCountedPointer@$$CBVCFileInfo@CFileInstaller@@@@V?$allocator@...@std@@@std@@QAEXXZ` | HEADER_POLICY | RELOCATION_MATCH | RELOCATION_MATCH | PASS |

The row now uses the shared-header form of landed 0x00A80A20 (NF189): `engine/CFileInstaller.h` + `stlport/fable_containers.h` and an explicit
instantiation of the shared clear body; no local class model remains. Identity: the clear of FilesToCopy / FilesToFinish (Ego_r type
`list<CCountedPointer<const CFileInfo> >`). The catalog name moves in the 0x00A80A20 style. Tracker: agree_unverified -> agree_std. The
HEAD strict grade was HEADER_POLICY (the local models), unchanged from HEAD at pre, so the C32 results check took it with ALLOW_HEAD_POLICY.

## Coordinator's checks (land_check reports)
- screen ($L/v1): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32XH done; no T3 line, live lock or open claim names any of the 1 rows
- results: RESULTS.tsv has one header and one line per row (1)
- stale: orig/ equals HEAD (2 files); head/payload.json equals a fresh payload for all 1 rows
- stale: HEAD graded into headwd/ and pk_all run on all 1 HEAD objects (pk_head_<addr>.tsv)
- lander: 1 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 1 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 0 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 1 rows): rows with a missing pair 0 of 1; control 0 of 0 table lines reproduced (0 through a slot), 0 not
- (group) tracker against base.json: exactly the 1 expected moves; agree_pdb 34467, agree_std 5676

## Debt
None.
