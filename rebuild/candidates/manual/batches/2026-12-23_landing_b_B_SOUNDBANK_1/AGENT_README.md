# B_SOUNDBANK_1: the sound bank classes take the names of the CASoundBank class record

Account B link-first kit (B4). Built with `respell_batch.py prep / build` of FullDecomp (hand row edits; `logs/B_SOUNDBANK_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 9ee6259132. Gated at ce4f1760c3. It needs no other open kit. Four shared headers change, one is new; **the virtual slots of engine/CASoundBank.h change for every includer** (point of its own below); no compiler flag changes.

Home: 0x00A0BD00 CASoundBank's default constructor (strong at HEAD, pick-any here).

No landed object outside the kit holds a copy under that name (outdiff).

## 1. What changes

**Problem.** The rows of CSoundBankLH and CASoundBank had made-up method names (LoadCompiledBank, vfunc_5, UnprovenSlot04_00a0ba20, ...). The class record of CASoundBank in Ego_r.pdb, FableWin.pdb and Ego_d.pdb lists slots 1 to 10 with names, order and prototypes, the same in all three, and it agrees with the table 0x0129C9AC (slots 1 to 8 pure, 9 and 10 with a body).

**Names closed: 2, one of them on the original list.** On the list: 0x00A0B980 CSoundBankLH::SetAtmosVolume. Also 0x00A0BAC0, the constructor of CSoundBankLH. Every landed row binds one spelling of each.

**The rows of the unit (14).** 0x00A0B630 Open, 0x00A0B6C0 Close, 0x00A0B6E0 SetBinaryLocation, 0x00A0BA20 GetSoundData, 0x00A0B8D0 IsSoundDataLoaded, 0x00A0B900 GetSoundDuration, 0x00A0B980 SetAtmosVolume, 0x00A0B990 SetAsAtmosBank, 0x00A0BA40 IsCriteriaRegistered, 0x00A0BDE0 IsAtmosBank, 0x00A0B8E0 GetAudioDriverCount and the constructor 0x00A0BAC0 of CSoundBankLH; 0x00A0BD20 IsCriteriaRegistered and 0x00A0BD30 IsAtmosBank of CASoundBank.

**Users of an old name (11).** 0x00A0B9A0, 0x00A3E430, 0x0042E17C, 0x00991C10, 0x00991750, 0x00417A58, 0x0066B080, 0x0066A920, 0x0066B120, 0x0066B280, 0x0066ACE0. Their own names stay, except the return type of 0x00A3E430 CreateSoundBank: CASoundBank*, as slot 1 of the CASoundManager class record has it.

**One thin row.** 0x00A0B6C0 (Close) includes the source of 0x00A0B9A0 (the destructor), one unit. The destructor expands Close; with two sources it would hold a second copy of Close, whose home is strong. OPTION_S.tsv has the line.

**CASoundBank's constructor, 0x00A0BD00.** Nothing in retail refers to it: its users expand it, and this is the COMDAT copy. Ego_r.pdb flags it as compiler-generated. The owner's rule for compiler-generated members does not cover default constructors, so engine/CASoundBank.h writes it out inline (`CASoundBank() { }`, opt-in FABLE_RETAIL_CASOUNDBANK_CTOR). The row has marked helpers in an anonymous namespace that make the compiler write it out. The name stays as landed. HOME_CHANGE.tsv states the change to pick-any: Fable.exe has the constructor inline in 0x00A0BAC0, which calls 0x0099A2F0 for the base and clears +4 and +8 itself, and has no call of 0x00A0BD00. Of the home's references 0x00A0BAC0 lacks only the store of CASoundBank's table 0x0129C9AC, so `inline_places.py` says MISSING: the constructor of the derived class stores its own table 0x0129C9DC there, which makes the first store dead. The deleting destructor 0x00A0BD80 joins the kit because its object held a differing unused copy of the constructor; it uses the shared header now. The copies of the constructor in 0x00A0BAC0 and 0x00A0BD80 are IDENTICAL to the home (comdat_cmp: 26 bytes, 2 relocations).

**What is descriptive.** CSoundBankLH is an RTTI class that no PDB lists. Its overrides carry the names of the base slots. Slot 11, the constructor's argument type and the members are descriptive. DESCRIPTIVE.tsv gives the basis per address. No PDB has a symbol line for 0x00A0BD20 and 0x00A0BD30; their names come from the class records.

**Names that stay open.** 0x0099A2F0 (0x005177E0, 0x006B4900, 0x009D58D0 and 0x009E2E30 bind it under other names) and 0x0099AF10 (0x00A3E4B0, 0x00A3E800).

**Headers.**

| Header | Change | Users |
|---|---|---|
| engine/CASoundBank.h | slots 1 to 10 with the record's names, for every includer; opt-in FABLE_RETAIL_CASOUNDBANK_SYMBOLMAP: the typed member PSymbolMap; opt-in FABLE_RETAIL_CASOUNDBANK_CTOR: the inline default constructor | every includer; the first opt-in: the CSoundBankLH unit, 0x00A0BD00 and 0x00A0BD80; the second: 0x00A0BD00, 0x00A0BD80 and 0x00A0BAC0 |
| engine/CSoundBankLH.h | opt-in FABLE_RETAIL_CSOUNDBANKLH_CLASS: the whole class. The opt-in FABLE_RETAIL_CASOUNDBANK_ATMOS_QUERIES goes | the 14 rows of the unit, 0x00A0B9A0, 0x00A3E430 |
| engine/LHA_CSystem.h | opt-in FABLE_RETAIL_LHA_CLOADBANKOPTIONS_CTOR: CLoadBankOptions' default constructor (user-written in both PDB records; the defaults are read from 0x00A0B630) | 0x00A0B630 |
| engine/CSoundManagerLH.h | opt-in FABLE_RETAIL_CSOUNDMANAGERLH_CREATESOUNDBANK: slot 1 CreateSoundBank is declared | 0x00A3E430 |
| engine/LHA_CEventTriggers.h | new: LHA::CEventTriggers, eight pure slots from the class records of FableWin.pdb and Ego_r.pdb | 0x00A0B900, 0x00A0BA40 |

**The slots of engine/CASoundBank.h change for every includer.** At HEAD the header declared slots 1 to 3 always and slots 4 to 10 behind two macros. Now all ten stand there unconditionally. The macros FABLE_RETAIL_SOUND_BANK_ATMOS_FLAG_PASS32 and FABLE_RETAIL_CASOUNDBANK_ATMOS_QUERIES have no effect any more. All row and test sources that can reach one of the changed headers were preprocessed with HEAD's headers and with the new ones. 36 rows outside the kit get another text (they stand in OWNERS.tsv); all 36 were compiled both ways: every section has the same bytes and the same relocation names. The gate compiles the includers again.

**The test of 0x006E5A00** (a landed row whose source does not change) derives a SampleBank from CASoundBank and overrode the old names. The kit carries its new text; the test passes.

**Rows (27).** 0x00A0B630 0x00A0B6C0 0x00A0B6E0 0x00A0BA20 0x00A0B8D0 0x00A0B900 0x00A0B980 0x00A0B990 0x00A0BA40 0x00A0BDE0 0x00A0B8E0 0x00A0BD20 0x00A0BD30 0x00A0BAC0 0x00A0B9A0 0x00A3E430 0x0042E17C 0x00991C10 0x00991750 0x00417A58 0x0066B080 0x0066A920 0x0066B120 0x0066B280 0x0066ACE0 0x00A0BD00 0x00A0BD80

## 2. Copies, tests, checks

**Copies that differ from a home that the kit does not change (NEQ).**

All stand at HEAD and stay byte for byte as they are.

| Row | Copy | Home | State |
|---|---|---|---|
| 0x0042E17C | CCountedPointer<CASoundBank>::ReleaseData | 0x0042F9A0 | used |
| 0x0042E17C | CCountedPointer<CASoundBank>::Reset | 0x0042FD6F | used |
| 0x00417A58 | CDefinitionManager::GetDef<CSoundDef> | 0x004196B2 | used |
| 0x0066A920, 0x0066B120 | CSoundInit::CSoundInit | 0x0041C930 | unused |

**Models that stay in a row.** Every class model that `local_models.py` finds in the staged row sources. All are at HEAD.

| Models | Rows |
|---|---|
| CNewFrontendGameComponent | 0x0042E17C |
| CGameSubsystem | 0x0066A920 0x0066ACE0 0x0066B080 0x0066B120 |
| CRandomGenerator, CSoundInit, CSoundPair, CTCBase, CTCPhysicsBase, CTCSoundPlayer, CThingSoundEmitter | 0x0066A920 0x0066ACE0 0x0066B080 0x0066B120 0x0066B280 |
| CCharString, CThing | 0x0066ACE0 |
| CMainGameComponent | 0x0066B280 |
| CActiveSound, CSoundEmitterLH | 0x00AAC5E0 |

**Tests.** 0x00A0B6C0 and 0x006E5A00 have a new test text. All other landed tests stay. `logs/kit_tests.log`.

**Class tables.** 0x00A0BAC0 and 0x00A0B9A0 write CSoundBankLH's table, 0x00A0BAC0, 0x00A0BD00 and 0x00A0BD80 CASoundBank's. The check of gate step 6 (`vtgate2.py`, `vtbetter.py`) passed for each before the build. NOHOME_BOOK.tsv has one line: the deleting destructor in slot 0 of CSoundBankLH's table, at the landed row 0x00A0BDF0.

**Call targets.** Every call and data reference of the 27 functions was compared with retail before the build: 278 references, no wrong target.

**Not in the kit.** 0x00A0B710 stands between the members of CSoundBankLH, but it landed as CShaderRenderManager::UpdateLightGlobals. Nothing refers to it, so there is no proof of its class.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`.

**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_SOUNDBANK_1, the sound bank classes take the names of the CASoundBank class record
- Body: 27 rows. CASoundBank's ten virtual functions have the names and prototypes that the class record has in all three PDBs, CSoundBankLH overrides them under the same names, and the eleven users call them so. The test of CScriptConversation::FrameUpdate follows the renamed base class.
