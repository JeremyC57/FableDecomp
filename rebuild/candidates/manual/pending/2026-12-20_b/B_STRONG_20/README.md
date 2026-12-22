# B_STRONG_20: 34 rows drop row-local copies and stand-ins and use the shared templates (GetDef<T>, GetSubDef<T>, vector, __copy_backward)

Account B link-first kit (B6), wave 1 of the strong-copy research: the groups of SR7, SR8 and SR9 that need no header edit. Built at 3ebf233653. Gated at d5a75d5992.

**Problem.** These callers reach their callee under a made-up name, or define their own strong copy of a template function that has a landed row (its home row). A link then
leaves the name open or keeps the wrong copy, and never uses the home row.

**Fix.** The row includes the shared headers and calls the shared template under the home's own name. No header is edited.

**Homes and rows (34 edited rows; the last column says whether every known binder of the home now uses its name).**

| Home | Name | Rows edited | Cleared |
|---|---|---|---|
| 0x0042AEDA (renamed) | CDefinitionManager::GetDef<NUISystem::CUIDef>(long) | 0x0042AEDA 0x0041D21B 0x00530EC0 | yes |
| 0x0042B374 (renamed) | GetDef<NUISystem::CUIIconsDef>(long) | 0x0042B374 0x0041D98A 0x0041D8E7 | yes |
| 0x00512E60 (renamed) | GetDef<CSoundThemeDef>(long) | 0x00512E60 0x004FE7F0 | yes |
| 0x008ABF80 (renamed) | GetDef<CThingObjectDef>(const CCharString&) | 0x008ABF80 0x00894AA0 | yes |
| 0x008ABFF0 (renamed) | GetDef<CThingCreatureDef>(const CCharString&) | 0x008ABFF0 0x00894AA0 | yes |
| 0x006A3060 | GetDef<CCarrySlotDef>(long) | 0x006A1270 | yes |
| 0x00696130 | CDefClassBase::GetSubDef<CCreatureStatsDef> | 0x00838BC0 0x00858A20 | yes |
| 0x006D3DC0 | GetSubDef<CWifeDef> | 0x006CF480 | yes |
| 0x0077D080 | GetSubDef<CHighlightItemDef> | 0x0077CB60 0x0077CBE0 0x0077CCA0 0x0077CD50 | yes |
| 0x007B9700 | GetSubDef<CTavernTableDef> | 0x007B8680 0x007B90F0 | yes |
| 0x008C33E0 | GetSubDef<CJackOfBladesBattleDef> | 0x008D99B0 0x00972340 | yes |
| 0x008E3300 | GetSubDef<CJackDragonDef> | 0x0094FFF0 0x009500E0 0x00950A30 0x00951D60 | yes |
| 0x00956590 | GetSubDef<CWhisperBattleDef> | 0x00954CD0 0x0096A7A0 | yes |
| 0x004CC290 | copy constructor of vector<pair<ETCInterfaceType, CTCBase*> > | 0x004C9560 0x004C9690 0x004C97B0 0x004CD2B0 | yes |
| 0x005930C4 | __copy_backward<pair<long, CDefPointer<const CContextSensitiveItemDef> >*> | 0x00594946 | **no**, see Left |

**Proof.** Every edited row grades RELOCATION_MATCH, and its graded function equals HEAD's under the respelt callee names (LEAFEQ.tsv).
- 28 rows change a name: 5 homes and 23 callers.
- 6 rows change no name in the graded function: 0x0041D21B 0x0041D8E7 0x00530EC0 0x007B90F0 0x009500E0 0x00951D60. They already called the right name but
  carried their own body for it. The stock builder reverts a row without a rename, so the kit was built with a private copy of respell_batch.py that lets these six
  through the same leaf-equality and pick-any checks. The gate is the shared one, unchanged.
- Copies: each function copy the ported rows gain that has a landed home (including the homes of this kit) is pick-any in both objects and comdat_cmp IDENTICAL to it.
- The landed rows outside the kit that already use a home's name and carry a copy of it were compiled and compared too: all IDENTICAL.
- The 10 homes that are not edited grade RELOCATION_MATCH at HEAD.
- 0x0041D8E7: nothing in its HEAD object refers to its strong GetDef<CUIIconsDef> copy; that copy is gone. Every other copy in its object is identical to HEAD's.

**Names.** GetDef and GetSubDef instances: FableWin.pdb lists all of them; Ego_r.pdb lists the GetSubDef ones too. The GetDef names are therefore one-PDB names, used as proven (owner rule,
2026-11-30). FableWin.pdb is the one PDB for all five renamed GetDef rows: 0x0042AEDA, 0x0042B374, 0x00512E60, 0x008ABF80 and 0x008ABFF0.
Ego_r has a GetDef<CSoundThemeDef> too, but only the overload that takes a string.
The tracker first read 0x0042B374, 0x00512E60, 0x008ABF80 and 0x008ABFF0 as catalog_standin, because auto-re-candidates.tsv still called them GetDef_<address>. ORACLE_EDITS.tsv
corrects those four names; the tracker, rerun with the kit's edits in place, reads all four as agree_pdb.
What each caller does with the def separates the byte twins. The vector copy
constructor 0x004CC290 is also a FableWin name. __copy_backward is an STLport spelling, in no PDB set. 0x0096A7A0 used a made-up CWhisperRetreatDef: the
def is CWhisperBattleDef, and its field at +0x3C is NumGetHitsBeforeSommersault.

**Left.**
- **0x00513160 is not in this kit.** The group GetDef<CThingCreatureDef>(long), rows 0x00513160 0x00836260 0x0089F4A0, was built and taken out again, because gate step 6b refuses it: 0x006CC6B0 and
  0x00894500 already use the name, but call their own pick-any copies with other bodies (33 and 116 bytes, the home has 108; 0x006CC6B0's calls a made-up FindDef). The five rows have to land together.
- GetDef<NUISystem::CUIMiscThingsDef> (home 0x0042B312) keeps strong row-local copies in 0x0041D8E7, 0x005C770C, 0x005EE3B3, 0x005FB630 and 0x005FB7E0, as at HEAD. Making only the first one pick-any is
  refused by step 6b, so that group of five stays open. 0x005FF190 and 0x00605570 also carry differing pick-any copies of it, unreferenced.
- 0x005930C4 is **not** fully cleared. 0x005939C7 and 0x00593EBB still bind it as `Helper` of a made-up class. They are two STLport forwarders with one and the same 21-byte body and no direct caller,
  so which name belongs to which is open.
- The two vector fill constructors 0x009D2A40 (vector<unsigned char>) and 0x00567560 (vector<char>) both hold the name vector<unsigned char>, as at HEAD. Their group (0x00567560 0x00560BB0 0x009CCB20
  0x00A5B590 0x00AC85D0 0x00826420) was built and taken out: 0x00560BB0 then emits a pick-any copy of std::__copy_trivial_backward, whose home 0x00405BC0 is strong, and step 6b refuses that. It comes
  in a kit of its own that handles 0x00405BC0 first.
- 0x007B90F0 keeps differing copies of 0x0065E133, 0x0065D7BA, 0x004676BB and 0x00467686; 0x0096A7A0 keeps those of
  0x00A01B50 and 0x0056D050. All are at HEAD too.

**Moves.** EXPECTED_MOVES.tsv (14).

## Landing
- Queue subject: `land: 34 rows call GetDef, GetSubDef, the pair vector copy constructor and __copy_backward through the shared templates, 5 homes get their real names, 14 tracker moves`
- Body: `Link-first (account B, B6, strong copies wave 1): 29 callers drop made-up callee names or their own template bodies for the shared headers; five CDefinitionManager::GetDef rows are renamed. Leaves unchanged (RELOCATION_MATCH), no header edit. 0x005930C4 is not fully cleared; the 0x00513160 group and the vector fill constructor group wait for kits of their own (README, Left). Built at 3ebf233653.`
