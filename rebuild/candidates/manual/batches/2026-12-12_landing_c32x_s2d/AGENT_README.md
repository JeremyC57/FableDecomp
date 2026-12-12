# C32X run s2d: 0x009919C0 CASoundManager::RegisterSoundBank (land AFTER s2di)

The Codex pass 32 row, on the shared engine/CASoundManager.h / CLipSyncDataBank.h / CASoundBank.h. Strict and plain
RELOCATION_MATCH, /Gr. DESCRIPTIVE_NAMES has 1 line, `one-source:caller-binding`: CMainGameComponent::InitSound binds the name at
00417a58, and the leaf is in no PDB name set. MANIFEST_RELABEL replaces the manifest's `_global::RegisterSoundBanks`.

| Row | Leaf | Test |
|---|---|---|
| 0x009919C0 | `?RegisterSoundBank@CASoundManager@@QAEXKABVCWideString@@00ABVCCharString@@@Z` | C32X port (`ovr/009919c0_test.cpp`), links the row: 48 cases, call trace, stored record, lip-bank deletions |

How the test port works:
- Codex's test was model-only. It also replaced the CLipSyncDataBank constructor through a banned linker directive.
- The port links the row object. A `CLipSyncDataBank::CLipSyncDataBank()` fixture builds a TestLip in place over the new object. The
  two virtual slots the subject reaches (0 = destructor, 1 = OpenReadOnly) are therefore the test's own.
- Defining that constructor emits the CLipSyncDataBank / CBankFileAsync / CBankFile / CBaseClass tables in the test. Every other
  virtual they name has a fixture that fails the test if it is ever called.
- No banned text.

## Landing order
After s2di (the 0x00992220 respell). Without s2di, this row's Reset pair splits the stand-in. TABLE_CHANGES: 8 adds, witness
009919c0. tabsim (s2di then s2d): 0 misses.

## Gates (evidence/GATES.txt)
- 009919c0: strict RELOCATION_MATCH PASS, nonstrict RELOCATION_MATCH PASS, purity genuine/genuine, banned -, pdb -,
  pk [2 EQ 19 NOADDR 1leaf], link [definers=2 no_object=0 own_dups=0], test links-row.
- About the warnings and the "1 new splits" line:
  - RELOC_NAME x2: the Reset stand-in (fixed by s2di) and the CRegisteredBank family names. STANDIN_LEAF: the manifest name (relabel).
  - The gate line's "1 new splits" is this row alone, without s2di. The split is 00992220.
- fx/gained.py: 0 holds (evidence/GAINED.txt). The 19 NOADDR copies are pick-any inline bodies, none reachable.
- postpk with s2di + s2d landed, checking s2d: OK, EQ 2 / NOADDR 19 (evidence/POSTPK_group.txt).

## Tracker (evidence/TRACKER_SIM.tsv = fx/groupsim s2di + s2d)
- 009919c0 agree_unverified -> agree_descriptive (this run); 00992220 standin -> agree_descriptive (s2di). 0 new splits.
- Naming debt, no status change: 009922f0, 00992510, 00993310 and 009939b0 are already split_unknown over the CSoundBankRecord /
  SRecord stand-in family. Each gains the CRegisteredBank spelling this row binds (the shared header's nested type).

## T3_PORT_QUEUE lines settled
None (case-insensitive grep: no line).
