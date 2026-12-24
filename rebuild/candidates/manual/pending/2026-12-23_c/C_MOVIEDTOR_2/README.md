# C_MOVIEDTOR_2: 17 script rows let the compiler make the movie destructor, and three more destructors with it

Account C link-first kit. 17 landed rows (`Main` of 17 quest script entities), a few switch lines less in each. No name, no shared header, no compiler flag and no test changes.

## 1. What changes, and why

Each row had the line `#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR`. It declares ~CScriptGameResourceObjectMovieBase (0x006E7B80) without a body, so that the compiler has to call it. The line goes in all 17.

**Why it is not needed.** The rows' own functions only call 0x006E7B80 in Fable.exe, one to ten times each; none calls the pointer's destructor 0x006E7AB0. VC7.1 makes the same choice without the line: every row's own function is still equal.

**What was wrong with it.** The deleting destructor in slot 0 of the class table called 0x006E7B80. In Fable.exe it has the destructor written out.

Four other copies in the same rows were wrong and in use. They are cured in the same edit:

| Function | Home | Rows | Cure |
|---|---|---|---|
| `??_GCScriptGameResourceObjectMovieBase` | 0x006E7BD0 | all 17 | the line above goes; in 0x00D33280 and 0x00D33730 also the declaration of `~CCountedPointer<CScriptGameResourceObjectMovieBase>` without a body, and the forward declaration that stood there for it |
| `??_GCScriptGameResourceObjectScriptedThingBase` | 0x007E7520 | 0x00D328C0 0x00D33280 0x00E40420 0x00EFCC50 0x00F000E0 | `#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR` goes |
| `_M_erase` of map<CCharString, CScriptGameResourceObjectScriptedThingBase> | 0x00CD344A | 0x00D328C0 0x00D33280 0x00D33730 0x00E8EF80 0x00F21880 0x00F22D80 | the existing switch FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY: declared only, so the call goes to the home |
| `~pair<const CCharString, CScriptGameResourceObjectScriptedThingBase>` | 0x00CD27B4 | 0x00D33730 0x00E8EF80 0x00F21880 0x00F22D80 | goes with `_M_erase`, its only user |

Changed lines, all of them: 17 + 5 switch lines and 2 + 2 declaration lines removed, 6 switch lines added, and a comment in 0x00D328C0, 0x00D33730 and 0x00ECD9E0 that named the old line. In 0x00D43DB0 the comment line "Flags: default" goes, because the row has no flags of its own in the catalog.

**Counts.** Used copies that Fable.exe does not have: 41 in these rows at HEAD, 9 with the kit.

## 2. Open work: nine used copies that stay

They are at HEAD in the same form. The kit does not change them.

| Row | Copy | Home | Form of the copy |
|---|---|---|---|
| 0x00E40420, 0x00E71F10, 0x00E8EF80, 0x00ECD9E0, 0x00F000E0 | `??_GCIsThingAlive@NScript` | 0x00CDF160 | 30 bytes, calls ~CIsThingAlive; Fable.exe has it written out |
| 0x00EFCC50 | `??_GCIsThingConscious@NScript` | 0x00CDDB10 | 30 bytes, calls ~CIsThingConscious; Fable.exe has it written out |
| 0x00DB5330 | `??_GCIsThingConscious@NScript` and `~CIsThingConscious` | 0x00CDDB10, 0x00EF7AB0 | the first calls the second, the second calls ~CScriptThing; Fable.exe has both written out |
| 0x00D33280 | `??_GCIsThingAlive@NScript` | 0x00CDF160 | 39 bytes; Fable.exe also stores the table of the base class CPredicateBase |

In the first six rows Fable.exe calls the predicate's destructor from the own function (0x00E241B0, 0x00EF7AB0) and has it written out in the deleting destructor.

- Cures tried for 0x00E40420 0x00CDF160: an inline destructor beside the constructor, and the same definition after the function that uses it. Both times VC7.1 writes the destructor out in the row's own function, which then differs.
- Cures tried for 0x00E71F10 0x00CDF160: the same two forms, the same result.
- Cures tried for 0x00E8EF80 0x00CDF160: the same two forms, the same result.
- Cures tried for 0x00ECD9E0 0x00CDF160: the same two forms, the same result.
- Cures tried for 0x00F000E0 0x00CDF160: the same two forms, the same result.
- Cures tried for 0x00EFCC50 0x00CDDB10: the same two forms with ~CIsThingConscious, the same result.
- Cures tried for 0x00DB5330 0x00CDDB10 and 0x00EF7AB0: the destructor's definition moved out of the `#pragma inline_depth(0)` region; the row's own function differs.
- For 0x00D33280 no cure was tried. Its switch FABLE_RETAIL_CPREDICATEBASE_NOVTABLE leaves that store out.

**Three rows that are not in the kit.** 0x00D823A0, 0x00E2A900 and 0x00EE2DB0 (`PlayCutscene`) have the same wrong deleting destructor. Their own functions call 0x006E7AB0, so they need that destructor out of line there and written out in the deleting destructor. Tried: the shared headers of the two resource classes in place of the local ones, alone and with `#pragma inline_depth(1)` at the end of the movie's block. The own functions differ both times (VC7.1 writes 0x006E7AB0 out).

## 3. Unused copies that differ

Nothing in the object refers to them, and the linker drops them. They are at HEAD in the same form. What they do differently was not run.

| Copy | Home | Rows |
|---|---|---|
| `CBasicString<char>::operator==(const char*)` | 0x004115A0 | 0x00E8EF80 |
| `CDefString::operator CCharString` | 0x00415DD0 | 0x00ECD9E0 |
| `CCountedPointer<CScriptGameResourceObjectScriptedThingBase>::ReleaseData` | 0x007E70E0 | 0x00D33730 0x00E40420 0x00F21880 0x00F22D80 |
| `CCountedPointer<CScriptGameResourceObjectScriptedThingBase>::operator=` | 0x008AB1E0 | 0x00D368D0 |
| `CScriptGameResourceObjectScriptedThingBase::operator=` | 0x008ABD10 | 0x00D368D0 |
| `clear` of the cast map's tree | 0x00CD3699 | 0x00D328C0 0x00D33280 0x00D33730 0x00E8EF80 0x00F21880 0x00F22D80 |
| `~CIsThingAlive` | 0x00E241B0 | 0x00D328C0 0x00D33280 |
| `~CIsThingConscious` | 0x00EF7AB0 | 0x00DADF80 |

## 4. Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 17 are equal, and all 3,209 references go to the address they have in Fable.exe (logs/calltargets.log); 11 of them go to a function that still has a stand-in name, as at HEAD.
- **Copies.** usedcopies.py compared every copy in the 17 objects with its home, the deleting destructors that only a class table uses included (logs/usedcopies.log).
- **Copies outside the kit (step 6b).** None, no function changes its name. The object of 0x00EFCC50 holds a pick-any copy of `CCounter::CCounter`, whose home 0x00CD4490 is strong. That is so at HEAD, and the kit does not touch it.
- **Class tables (step 6).** All 17 objects hold class tables; the gate's check of the slots reads them without a refusal, and the kit changes no slot's name.
- **Selection change (step 7d).** None: 17 rows measured, 17 unchanged. So no home changes.
- **Tests.** All 17 are unchanged and pass (logs/kit_tests.log).
- **Local models.** None new.

**Counts by list entry.** name_risk/research/used_copies: 17 entries of home 0x006E7BD0, 6 of 0x00CD344A, 5 of 0x007E7520 and 4 of 0x00CD27B4 in the full scan of 2026-12-24.

**Names this kit helps to close.** None; no name changes. EXPECTED_MOVES.tsv is empty.

**LEFT.tsv.** Empty.

**Not checked.** The game was not run. The order of functions in a linked image was not looked at.

**Gate.** The full gate passed on FullDecomp-C e5f10cf3f5; stage sha b335252252cbcf3d0bd3fe88aa2e898eba9b8646.

## Landing

- Queue subject: land: 17 script rows make retail's own deleting destructor of the movie class
- Body: the rows declared ~CScriptGameResourceObjectMovieBase without a body, so their copy of its deleting destructor called it, which Fable.exe's does not. Their own functions never needed the line. It goes, and with it wrong copies of the deleting destructor of CScriptGameResourceObjectScriptedThingBase, of the cast map's _M_erase and of its pair's destructor. Every own function still equals Fable.exe. Nine used copies of the predicate destructors stay as open work.
