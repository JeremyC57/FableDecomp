# C32X run d67890: new row 0x00D67890 NScript::CQ_GuildTrainingWoodsWillScript::Main (Codex pass 32)

Row: 0x00D67890 `?Main@CQ_GuildTrainingWoodsWillScript@NScript@@UAEXXZ` (Ego_r + FableWin). New row (no build_candidates.ps1 entry); C32V run form.
Codex's source and test are used unchanged (no override).

## Landing order
**Land after, or in the same commit as, the in-place unit `runs/vtsf`** (the CSpawnedFunc slot owners 0x00CDD410 / 0x00CDD420). The row emits
the vftable `??_7?$CSpawnedFunc@VCQ_GuildTrainingWoodsWillScript@NScript@@@@6B@` (retail 0x012D1E1C). Its slots 5 / 6 are the base's
OnPredicateFail / OnInterrupted, and at HEAD those owners' selves are the stand-in `?Hook@T@@QAEXXZ`. vtsf respells them. No BOUNDS line: the row
fills its extent.

## Gates (evidence/GATES.txt)
- Grade: RELOCATION_MATCH PASS, strict (LANDVERIFY_STRICT_HEADERS + _LEAF) and non-strict.
- Test: PASS, but model-only, so it lands under R-HOSTMODEL with a debt line (DEBT.tsv).
- Purity: genuine for source and test; no banned text. PDB sets: egor, fablewin. objcheck9: 0 bad.
- pk_all (--merge-anon --fold-eg): 16 EQ, 53 NOADDR, no NEQ.
- Full-definer /FORCE link: 18 definers, no_object 0, own duplicates 0.
- vt, by ruling R-VT-NORTTI (the row's two template vftables carry no RTTI):
  - vtnortti with vtsf's selves and this run's table line 0x012D1F4C: **GATE2 OK** (evidence/VTNORTTI_with_vtsf.txt).
    - CEntityScriptBinding 0x012D1F4C: 2 slots OK.
    - CSpawnedFunc 0x012D1E1C: 7 slots OK; slot 0 `??_E` bytes EQ.
    - CScriptGameResourceObjectBase and CScriptGameResourceObjectScriptedThingBase: OK.
  - vtgate2's only BAD lines (evidence/VT_with_vtsf.txt) are "retail vftable not found" for those two template tables, which have no RTTI.
  - At HEAD selves (evidence/VT_00d67890.txt), slots 5 / 6 are BAD (`want ?Hook@T@@QAEXXZ`); vtsf clears them.
- TABLE_CHANGES (four adds, from the row's relocations):
  - `??_7?$CEntityScriptBinding@VCQ_GuildTrainingWoodsWillScript@NScript@@@@6B@` -> 0x012D1F4C. This is the witness line, per ruling R-NORTTI-WIT.
  - `?Alloc@CWillWhisper@...` -> 0x00D68720
  - `?WatchForTermination@...` -> 0x00D68600
  - `?DoMission@...` -> 0x00D68AE0
- Tracker sim: 3 moves, 0 new splits. 00d67890 `-` -> agree_pdb; 00d68ae0 `-` -> agree_pdb; 012d1f4c `-` -> agree_pdb.
  0x00D68720 and 0x00D68600 are already agree_pdb.

## T3_PORT_QUEUE lines settled
None (the queue has no line for 0x00D67890, 0x00D68AE0 or 0x012D1F4C).

## What changed against Codex's return
Nothing in the source or test. Added: the four table lines, including the R-NORTTI-WIT witness line, and one debt line.
