# Landing BEH27 (2026-12-06): uOB (CThingObject ctor unit), uPS, uVL

| record | rows | kind |
|---|---|---|
| this (uOB) | 0x007031C0 CThingObject ctor onto the shared headers; OnCreate 0x007032F0 (MAE port); IsCover 0x00703780 (`vfunc_64`); 0x0087C420 `?IsOfType@CTCSinglePersonOccupiable@@QBE_NW4EOccupyType@@@Z`; 0x007042A0 `??1CThingObject@@UAE@XZ` and 0x00704280 `??_GCThingObject@@UAEPAXI@Z` (FableWin, one PDB set) as thin rows of the ctor (HEAD's `/Oa` on 0x007042A0 dropped); headers: CThingObject.h `_CTOR`, CTCSinglePersonOccupiable.h `_ISOFTYPE`, new EOccupyType.h (Ego_r LF_ENUM), NGraphicAppearance_CTCGraphicAppearanceSprite.h `_ROTATION`, COccupiableDef.h `_STATGETTYPENAME` (coordinator grant: DEF's header, DEF22 not using it); TABLE_CHANGES 4 made-up binder deletes; relabel 0x00703780 / 0x007042A0 | port x6 |
| `..._beh27_uPS` | 0x0083D940 made-up `QAE_NPAV` -> `?SerialiseGameState@CThingPhysicalSwitch@@UAE_NAAVCPersistContext@@@Z` (Ego_r + FableWin) on the shared headers; add-only `_SERIALISE` in CThingPhysicalSwitch.h | port |
| `..._beh27_uVL` | 0x0083B3B0 CThingVillage::DrawIsDrawable now binds `PeekComponent`; TABLE_CHANGES deletes the made-up `?GetDisplayEngine@@YAPAVCDisplayEngine@@XZ` binder of 0x004C7A70 | port |

Coordinator checks: every header base unchanged since the agent's worktree (a97a0180b1); diffs add-only inside new `#ifdef`s, the two moved
assert blocks pinned with FABLE_STATIC_ASSERT_AT (hdrcheck2 every existing macro `=same`; includer proofs 248 and 17 files, 0 differ).
land_check pre PASS x3; land 6 + 1 + 1, 0 held. pk: uPS / uVL 0 NEQ; uOB four findings, all `??0?$CIntelligentPointer@VCThing@@@@QAE@XZ`
EQ_AMBIG at equal length (18 v 18, 0x004B6830 / 0x006C4CE0) on the two thin rows, which R-WFB1-AMBIG counts as EQ (as beh26_uSW); HEAD had 2
NEQ on these objects, now cured. Witness OK x3 (uOB 22 of 22 control lines). Table lines: the agent's 20 `??_7CThingObject` slots plus 5
derived (OnCreate / IsCover slots, the `??1CThingObject` and `GetSubDef<COccupiableDef>` 0x0087C490 NF501 adds), each manifest name checked;
one derived IsOfType line skipped (conflict: 0x006A8930 / 0x006A89E0 still bind other spellings, NAME_FIXES 1-2). Tracker exactly the 8
expected moves (agree_pdb 33,615). Hand step: T3 nf310 line 0x006A5AF0 closed (its last binder 0x0083D940 ported by uPS; the table holds
only the PDB spelling there; `..._beh27_uPS/T3_CLOSED.tsv`). No rulings were needed.

## Open (`PRIORITY beh28`)
0x006A89E0 / 0x006A8930 IsOfType callers (local models); 0x00702C60 with 0x00415FD3 `?DivideByGameSpeed@@YGMM@Z` ->
`?ConvertWFToSeconds@CMainGameComponent@@SIMM@Z` and the 0x0096F570 port as one unit; 0x004C7A70's four remaining made-up binders;
0x00411010 template `Transfer` (49 call sites); 0x00849700 / 0x00849380 / 0x00833010; T3 nf437's six rows; the behaviour pool.

Worktree HEAD at hand-back a97a0180b1; landed on d070efc448.
