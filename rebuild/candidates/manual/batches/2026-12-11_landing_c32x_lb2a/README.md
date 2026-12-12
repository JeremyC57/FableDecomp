# Landing c32x_lb2a (2026-12-11): C32X run lb2a: unit FAM:lowerbound-tcinterface part 2, slice a of 3 (lb2a + lb2b + lb2c land together, after runs/lb1)

Agent C32X (Codex pass 32 return, unit FAM:lowerbound-tcinterface part 2; part 1 landed as c32x_lb1 at 3753ef0547), coordinator
account A, landing group C32XQ (session_kit run_template: land_check pre / land / post). lb2a/b/c land together and with lb1 clear the
LowerBound hold on six Codex rows (0x00701010, 0x008E28F0, 0x00957C30, 0x00961CA0, 0x0096AC20, 0x009216E0). Agent README: AGENT_README.md.

## Rows (in place; RESULTS.c32w is the agent's grade table)

| address | old leaf | new leaf | HEAD strict | new strict | new plain | test |
|---|---|---|---|---|---|---|
| 0x0093C2F0 | `?IsRunnable@CAIStateGroup_StealthSeekEnemy@@UAE_NXZ` | `?IsRunnable@CAIStateGroup_StealthSeekEnemy@@UAE_NXZ` | HEADER_POLICY | HEADER_POLICY | RELOCATION_MATCH | PASS |
| 0x0074EE90 | `?RewardHeroWithItems@CTCContainerRewardHero@@QAE_NXZ` | `?RewardHeroWithItems@CTCContainerRewardHero@@QAE_NXZ` | HEADER_POLICY | HEADER_POLICY | RELOCATION_MATCH | PASS |
| 0x00606300 | `?OnSerialise@CTCInventoryMap@@MAEXAAVCPersistContext@@_N@Z` | `?OnSerialise@CTCInventoryMap@@MAEXAAVCPersistContext@@_N@Z` | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x005CDCCB | `?FrameUpdate@CTCInventoryStats@@UAEXXZ` | `?FrameUpdate@CTCInventoryStats@@UAEXXZ` | HEADER_POLICY | HEADER_POLICY | RELOCATION_MATCH | PASS |
| 0x005CDBBE | `?GetStatsPersonalityValueRenown@CTCInventoryStats@@QAEMXZ` | `?GetStatsPersonalityValueRenown@CTCInventoryStats@@QAEMXZ` | HEADER_POLICY | HEADER_POLICY | RELOCATION_MATCH | PASS |
| 0x006594BB | `?UpdateCrowds@CTCVillage@@AAEXXZ` | `?UpdateCrowds@CTCVillage@@AAEXXZ` | HEADER_POLICY | HEADER_POLICY | RELOCATION_MATCH | PASS |
| 0x0082DEF0 | `IsUnlocked` | `IsUnlocked` | HEADER_POLICY | HEADER_POLICY | RELOCATION_MATCH | PASS |
| 0x0082DE20 | `CountMoneyBags` | `CountMoneyBags` | HEADER_POLICY | HEADER_POLICY | RELOCATION_MATCH | PASS |
| 0x0064A1AE | `Update` | `Update` | HEADER_POLICY | HEADER_POLICY | RELOCATION_MATCH | PASS |

## Form
Each TU's out-of-class CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound definitions (strong, COMDAT selection 1) become
`inline __declspec(noinline)`, so every copy is pick-any (selection 2, 60 B, sha1 7fc0626bb2fd = the owners' bytes). Bodies made the
retail 60-byte owner body on 0x005CDCCB, 0x005CDBBE, 0x006594BB, 0x0064A1AE (`#pragma optimize("ty", on)` around the definitions in size-mode TUs, as engine/CVectorMap.h
does). No header changed. Link (lb2a evidence/LINK_lb2.txt, 44 objects: lb1 + lb2a/b/c rows, both owners, the nine Codex rows): 2
duplicates at HEAD, 0 now.

## Coordinator's checks (land_check reports)
- screen ($L/lb2a): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32XQ done; no T3 line, live lock or open claim names any of the 9 rows
- results: RESULTS.tsv has one header and one line per row (9)
- stale: orig/ equals HEAD (18 files); head/payload.json equals a fresh payload for all 9 rows
- stale: HEAD graded into headwd/ and pk_all run on all 9 HEAD objects (pk_head_<addr>.tsv)
- lander: 9 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 9 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 12 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 9 rows): rows with a missing pair 1 of 9; control 24 of 24 table lines reproduced (0 through a slot), 0 not
- (group) tracker against base.json: exactly the 0 expected moves; agree_pdb 34477, agree_std 5675

## Debt
None (pre-existing own_split / truncated `// Leaf:` items queued: SPLIT:0082de20-islocked, LEAF:0066ba80-008a8f20).
