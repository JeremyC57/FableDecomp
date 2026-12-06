# runs/uTF (agent BEH28, 2026-12-06): the two CThingFilter local models calling 0x0087C420 under other spellings, onto the shared headers

Worktree HEAD 061edc849f. Grade: vland strict headers + strict leaf, `--recheck-landed` (`logs/vland_new.log`): RELOCATION_MATCH x2, both tests
PASS (registered PassPatterns `006a8930_TEST PASS` / `006a89e0_TEST PASS`). One WARN STANDIN_LEAF on 0x006A89E0 (the catalog name
`CThingFilter_IsOccupiableOfType::operator()` is made up; relabel.tsv fixes it). No header change.

| address | old self | new self | grade |
|---|---|---|---|
| 0x006A8930 | `??RCThingFilter_IsMySleepPoint@@QBE_NABVCThing@@@Z` | same (Ego_r 0x005A48A0 + FableWin 0x01F95940) | RELOCATION_MATCH (EQ 164 trial; catalog length 164) |
| 0x006A89E0 | `??RCThingFilter_IsOccupiableOfType@@QBE_NABVCThing@@@Z` (made up; Leaf line truncated) | `??RCThingFilter_IsPreferredFirePoint@@QBE_NABVCThing@@@Z` (Ego_r 0x005A4970 + FableWin 0x01F959D0) | RELOCATION_MATCH (EQ 80 trial) |

Name proof for 0x006A89E0: both PDB sets name `??RCThingFilter_IsPreferredFirePoint@@QBE_NABVCThing@@@Z`, adjacent to IsMySleepPoint (Ego_r 0x005A48A0 ->
0x005A4970; FableWin 0x01F95940 -> 0x01F959D0) as retail 0x006A8930 -> 0x006A89E0; the landed binder 0x0095DB90 (GetAllThingsInRoughArea with
CFilter_Bind2<CThingFilter_IsPreferredFirePoint, ..>) already binds this spelling at 0x006A89E0; the body tests OCCUPY_TYPE_PREFERRED_FIRE_POINT (4).
Class model: engine/CThingFirePointFilters.h (the empty functor, Ego_r 1 byte). 0x006A8930's class (Ego_r 4 bytes, Sleeper +0) has no engine
header: declared in the row (no-header precedent).

Checks: relocation symbols (`logs/relocs.txt`): both rows bind 0x0087C420 as `?IsOfType@CTCSinglePersonOccupiable@@QBE_NW4EOccupyType@@@Z` (its self,
Ego_r + FableWin) and 0x004365B0 as the const LowerBound; 0x006A8930 binds 0x00A01B50 `?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ`.
pk_all 0 NEQ (PK_post.tsv); vtgate2 GATE2 OK x2 (no vftable); land_check pre: real FAIL only on the claim line (agents hold no claim), no-claim copy
PASS (`logs/REPORT_pre_noclaim.md`). holds: no T3 line names the rows. Retail callers (tools/callsites.py): 0x0087C420 has exactly three (0x006A8930, 0x006A89E0, the
landed 0x00703780), all on the PDB spelling after this run; 0x006A89E0 is called from 0x0095DB90 and from uncatalogued code after the 0x0095CDF0 row's end
(site 0x0095CE8B, in the 0x0095CE51..0x0095CEBF gap: no catalog or manifest row, nothing landed; logs/callsites_*.txt, E8 + E9 scan); 0x006A8930 from 0x0092C8A0 / 0x009697E0 / 0x00969FB0.

Tables: TABLE_CHANGES.tsv deletes the two made-up binder spellings of 0x0087C420 (`QBE_NK` witness 0x006A89E0, `QAE_NW4EOccupyType` witness 0x006A8930).
DERIVED_TABLE_CHANGES.tsv (my own prediction of the NF501 witness pass, hand-written, not witness501s output: for the EXPECTED_MOVES measurement only, not to apply as a table change): the NF501 witness `add` the landed leaf derives (one: the 0x006A89E0 twin is the same pair, a dup that apply_table
rejects). relabel.tsv: 0x006A89E0 -> CThingFilter_IsPreferredFirePoint operator().
EXPECTED_MOVES (after relabel, with the derived add): 0x006A89E0 split_fixable -> agree_pdb; 0x0087C420 split_fixable -> agree_pdb (closes BEH27
NAME_FIXES 1-2).
