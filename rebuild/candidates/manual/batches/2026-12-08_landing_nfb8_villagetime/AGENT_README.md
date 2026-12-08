# villagetime (NFB8, acctB_b12a7) -- 0x006BB2F0 is CGameTimeManager::SetAsUsingVillageTime(bool)

**Serves B's landed 0x00500540 CWorldMap::LoadRegion** (`batches/2026-12-08_landing_acctB_b12a7`): it landed with one WARN RELOC_NAME on
0x006BB2F0, because its binding `?SetAsUsingVillageTime@CGameTimeManager@@QAEX_N@Z 006bb2f0 00500540` disagreed with this row's self. After this
run the self is that spelling: one address, one name (self, binding, catalog). No B address is touched.

| address | old | new |
|---|---|---|
| 006bb2f0 (self) | stand-in `?M@C006bb2f0@@QAEXH@Z` (Leaf `??0CXMVPlaybackInfo@`, local `C006bb2f0` model) | `?SetAsUsingVillageTime@CGameTimeManager@@QAEX_N@Z` |
| catalog / manifest | `CXMVPlaybackInfo::CXMVPlaybackInfo` | `CGameTimeManager::SetAsUsingVillageTime` (relabel.tsv) |

## Name evidence (two PDB sets)
- Ego_r.pdb 0x006F6A90 (egor_pdb_names.tsv line 14400; egor_obj_functions.tsv: `release\game_time_manager.obj` index 6, S_GPROC32, code_size 7) and FableWin.pdb 0x024601F0
  (fablewin_pdb_names.tsv line 66722, between IsTimeStopped 0x024601C0 and SetTimeAsStopped 0x02460320): `?SetAsUsingVillageTime@CGameTimeManager@@QAEX_N@Z`. Proven: no descriptive line.
- Ego_r's game_time_manager.obj order IsDay 0x006F6A60 -> SetAsUsingVillageTime 0x006F6A90 -> GetTimeAs24HourClock 0x006F6AA0 = retail
  0x006BB2C0 (landed IsDay) -> 0x006BB2F0 -> 0x006BB300 (landed GetTimeAs24HourClock). FableWin's CWorldMap::LoadRegion calls it at 0x01C86E5F,
  retail's LoadRegion at 0x00500876 (B's record, not re-read here: no FableWin binary on this machine). Both CXMVPlaybackInfo ctors are lib_xmv_player.obj (Ego_r 0x00B21AF0 / 0x00B21B00).
- Callers (evidence/CALLERS.txt): only 0x00500876 and 0x005009C6, both inside 0x00500540; no data dword holds the address.

## Body (confirmed against the PDB member)
Retail `c6 41 18 00 c2 04 00` = `mov byte ptr [ecx+18h],0 ; ret 4`: 7 bytes = the Ego_r symbol's size; +0x18 = UsingVillageTime (Ego_r
CGameTimeManager layout, the header's FULL class). The argument is never read: the store is the constant false, so the body is
`UsingVillageTime = false;` (FableWin's LoadRegion still passes the region def's UseVillageTime, B's row). Purity genuine / genuine.

## Port
- engine/CGameTimeManager.h with the existing `FABLE_RETAIL_CGAMETIMEMANAGER_FULL` (the complete Ego_r / FableWin class: it declares
  `void SetAsUsingVillageTime(bool p0);` and `bool UsingVillageTime;` at +0x18). **No header change** (no HEADERS/, no ppid needed). B's narrow
  opt-in `FABLE_RETAIL_CGAMETIMEMANAGER_SETASUSINGVILLAGETIME` stays as it is (the narrow model has no UsingVillageTime member).
- No `// Flags:` line (catalog default, as HEAD).
- Test: calls the row through a minimal declaration of the member (the row's mangled name); checks +0x18 cleared for both arguments and no
  other byte touched; prints `006bb2f0_TEST PASS` (pass pattern changed from HEAD's `OK_006bb2f0`, given by the test's `// Pass:` line).
- Source path keeps its HEAD name `rebuild/src/compiled/00/6b/CXMVPlaybackInfo_CXMVPlaybackInfo_006bb2f0.cpp` (a rename to
  `CGameTimeManager_SetAsUsingVillageTime_006bb2f0.cpp` is cosmetic, the coordinator's call); the test likewise.

## Gates (evidence/)
- GRADE_head_*: MATCH PASS non-strict (WARN STANDIN_LEAF); strict LEAF_MISMATCH(?M@C006bb2f0@@QAEXH@Z).
- GRADE_new_*: **MATCH PASS strict and non-strict**; one WARN STANDIN_LEAF naming the old catalog label (payload carries HEAD's catalog);
  `standin_leaf.standin(new self, 'CGameTimeManager::SetAsUsingVillageTime')` = None, so it clears with relabel.tsv. GRADE_after_* (sandbox with
  the run's self / relabel applied): MATCH PASS, the same warn for the same reason.
- RELSYM 0 problems. pk (pk_new / PK_MAIN): the object defines only the self (no COMDAT, no relocation): nothing to compare.
- PPCHECK 2 same / 0 DIFF; VTGATE2 / vtmi GATE2 OK (new and HEAD); PURITY genuine / genuine.
- CENSUS_villagetime.txt: 139 landed sources naming CGameTimeManager / CXMVPlaybackInfo / C006bb2f0 / SetAsUsingVillageTime, compiled, 0 CLFAIL:
  only HEAD's row defines the old spelling, nobody references it; only B's 0x00500540 references the new one. **No other landed binder.**
- TRACKER_villagetime.txt: exactly 1 move, 0x006BB2F0 split_fixable -> agree_pdb (EXPECTED_MOVES.tsv).
- land_check pre stops at the claim (coordinator's); lcrest **PASS**.

## Tables
- TABLE_CHANGES.tsv: none. **reloc_bindings lines deleted or respelt: none.** The existing line `?SetAsUsingVillageTime@CGameTimeManager@@QAEX_N@Z
  006bb2f0 00500540` (B's) now equals the self; it is kept (deleting it is optional, the coordinator's call).
- SELF_SYMBOLS.tsv: 006bb2f0. relabel.tsv: 006bb2f0 -> CGameTimeManager / SetAsUsingVillageTime.
