# C_STRINGS_1: 49 rows call the string constructors and destructors under their own names

Account C link-first kit, plan C3 (link_first/agents/C/plans/C3), group G02, first part: callers. Names only: every row's own function keeps its bytes, and all but one (0x00406F70) keep their name. One shared header gets an opt-in that is off by default.

**Problem.** The rows declared private stand-ins for CCharString and CWideString functions: `Dtor_0099eae0`, a struct `StrA`, a class `CWideStringText`. The call went to the right place in Fable.exe, but the name existed nowhere, so a link had nothing to join it to.

**Fix.** The rows use CCharString and CWideString, most of them from fable_string.h, some through the class they already had. No cast views and no new class names.

**0x00406F70** (CUserProfileManager::GetAutoSavePathName) had local models of both string classes, of CUserProfileManager and of its three callees. It uses the shared headers now. Its own name gets the `const` of Ego_r.pdb and FableWin.pdb, and CreateSaveGame (0x00406E30) and operator+ (0x0099BFF0) get the names of their landed homes. The declaration comes from engine/CUserProfileManager.h under the new opt-in FABLE_RETAIL_CUSERPROFILEMANAGER_AUTOSAVEPATHNAME: one line, declared only, PDB name and address in the comment, off by default. The port follows account B's text for this row.

**Four deleting destructors** (0x0042FEAC, 0x00455C1D, 0x00578CB2, 0x0057F1C7) name the destructor with its class, `m_string.CCharString::~CCharString()`. With the plain call the compiler would add CCharString's own deleting destructor to the object. These rows are built for size, so that copy would have 28 bytes where its home 0x004133A0 has 30. The bytes of the rows are the same either way.

**Four rows where a type changes.** Each follows from the callee, which is a CCharString or CWideString function in Fable.exe:
- 0x00B59760: the virtual function in slot 9 returns a CCharString; the row had an out parameter of a made-up type `Loc` and passed it to a stand-in. The string is destroyed at once.
- 0x005E0DE0: the member at +0 is a CCharString; the row had a made-up polymorphic base with the destructor 0x0099EAE0.
- 0x00414EF0: the row's `RingVec` holds pointers to CCharString instead of a made-up `Ring`.
- 0x009A64B0: the local CWideString stood in a namespace named after an address, `N_0099af00`. The namespace is gone, the class is the same.

**Structs that get members.** 13 rows had a struct that they only declared, and reached its members through a cast and an offset: `SymPair` in 0x00927BE0 and `FableDestHost_<address>` in 0x008FE880, 0x0098CEC0, 0x009E63F0, 0x00A3FD40, 0x00A9C910, 0x00A9C980, 0x00A9C9A0, 0x00CB6400, 0x00CD27B4, 0x00CD44E0, 0x00CD45C0 and 0x00CD4FD0. The struct now has its CCharString members at the offsets the function uses, so the row destroys them as members (`self->m_4.~CCharString()`). The struct names are the ones the rows had; what the pair types are called in Fable.exe is not known from these functions. local_models.py lists the 13 as REVIEW for this reason.

| Callee | Address | Rows |
|---|---|---|
| ~CCharString | 0x0099EAE0 | 38 |
| CWideString() | 0x0099AED0 | 6 |
| ~CWideString | 0x0099B510 | 2 |
| CWideString(const CWideString&) | 0x0099B720 | 1 |
| CWideString::operator const wchar_t* | 0x0099AF00 | 1 |
| operator+(const wchar_t*, const CWideString&) | 0x0099BFF0 | 1 |
| CreateSaveGame | 0x00406E30 | 1 |

**Evidence.** All seven callees are landed rows under these names. The PDBs spell the wide strings of the last three with native wchar_t; the landed homes spell them with unsigned short, as this lane builds, and the callers follow the homes.

**Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 49 are equal. This is a stronger check than the plan's `source_a` column, which only says that the relocations could be mapped.

**Counts.** The 49 rows carry 38 of the 55 entries of group G02 (entry numbers 187 to 265 and 307).

**Tests.** The behaviour tests of all 49 rows pass. The tests of 0x00406F70 and 0x00927BE0 follow the new names.

**Left.** Four rows that copy a string (0x004B82D0, 0x006F0560, 0x0086AAF0, 0x00A6ED60) also had a wrong name of their own; they are in C_STRINGS_4. 0x00438570 and 0x00699090 of the plan's group need another port first. Rows that keep a made-up class name of their own (for example `T` in 0x00755830) keep it: nothing in the image names the class.

**Copies.** No row brings a copy of a function that differs from its home (steps 5 and 6b, logs/step5_6b.log), and no landed object outside the kit holds a differing copy of the one new name (0 outside copies). No row changes from a strong definition to a pick-any one, and none is an Option S row.

**Tracker findings of the build.** Four callees gain although the build predicted no move: 0x00406E30, 0x0099AED0, 0x0099AF00 and 0x0099BFF0. In each the second spelling came from a row of this kit and is gone now, so one name is left. They were added to EXPECTED_MOVES.tsv by hand.

**Checks.**
- Own functions: see Bytes. The build also compared each with the object of HEAD (LEAFEQ.tsv).
- Shared header: every unit that includes engine/CUserProfileManager.h was compiled before and after; only 0x00406F70 itself differs.
- Behaviour tests on the staged kit: 49 PASS (logs/kit_tests.log). Call targets: 129 references, 0 wrong (logs/calltargets.log). Five of them still use a name that differs from the one of the landed home (in 0x00455C1D, 0x0045CE22, 0x009A64B0, 0x00A9C910 and 0x00A9C9A0); they are none of the string functions and the kit does not change them. Pre-check: logs/precheck.log. Full gate: logs/land_check.log.

**Not checked.** The game was not run.

**Names this kit helps to close.** 0x0099EAE0 (~CCharString): 38 callers of account A's list. 0x0099B510 (~CWideString): two, 0x004404B0 and 0x004B7630. The other six names of the list have no caller here.

## Landing

- Queue subject: land: 49 rows call the string constructors and destructors under their own names
- Body: private stand-ins for CCharString and CWideString functions give way to the shared string classes. The function of every row keeps its bytes. engine/CUserProfileManager.h gets one declaration as an opt-in, off by default.
