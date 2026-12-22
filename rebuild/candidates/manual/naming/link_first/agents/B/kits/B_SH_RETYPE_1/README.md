# B_SH_RETYPE_1: 15 rows whose objects had a stand-in name now define the PDB name their callers already bind

Account B link-first kit (B7). Built with `respell_batch.py prep / build --headers` (hand ports; `logs/B_SH_RETYPE_1.tsv`, `logs/edits.patch`). Built at 5d26247007. Gated at 47a9805567.

**Problem.** For these functions the landed callers bind the PDB name, but the object of the function itself was compiled on a row-local class and defines another name. The link then finds no body. B_SELFLINES_1 left 14 of them out for
that reason (13 are here); 0x0075C420 and 0x009CD330 join because they are the same units.

**Change.** Fourteen bodies now compile on the shared headers, so the object defines the PDB name. All leaves keep retail's bytes.

| Rows | Form |
|---|---|
| 0x00433227 | GFSerialiseVectorBinaryOut<CCharString> from its shared template body |
| 0x00595A06 | CFrontEndManager::SetMainMenuDefName, protected (header opt-in); map operator[] 0x0059B5D7 is declared only |
| 0x006C3E80 | CTCFadeOutAndIn::UpdateFadingThings: landed text, the member becomes private and the tagged `__find_if` 0x006C4270 takes its real name |
| 0x00700400 | CReactionMatch_Sphere::Match on the header's polymorphic class |
| 0x0075C280 0x0075C420 | one unit: 0x0075C280 holds TransformVector and TransformPosition, 0x0075C420 is an Option S thin row of it. 0x0075C420 held a STRONG made-up body of TransformVector under the PDB name; that body is gone |
| 0x00770D60 | vector<list<CWeaponTrailEntry> >::resize with the full STLport names; `_M_fill_insert` 0x00770990 is declared only |
| 0x009CD330 0x009D1320 | CBankFile::WriteData (was the made-up WriteEntryData) and UpdateEntry (header opt-in for WriteData) |
| 0x00A0B320 0x00A62F30 0x00A75DA0 0x00A75FC0 0x00A76010 0x00A77D60 | shared headers, PDB access and parameter types |

**Names.** SetMainMenuDefName, UpdateFadingThings, WriteData and WritePadding are in Ego_r.pdb and FableWin.pdb, same spelling and access in both; none of them is in Ego_d. The PDB names of all fourteen retyped rows are in Ego_r.pdb and FableWin.pdb as well.

**Header edits (2).** `engine/CFrontEndManager.h` gets `FABLE_RETAIL_CFRONTENDMANAGER_SETMAINMENUDEFNAME` (used only by 0x00595A06), `engine/CBankFile.h` gets `FABLE_RETAIL_CBANKFILE_WRITEDATA` (used only by 0x009CD330 and
0x009D1320). Each adds one declaration, off by default, no layout change. The builder compiled all 128 landed rows that include one of the two headers, at HEAD and with the edit: every section, relocation and symbol is equal (only the object's own path in .debug$S differs). No other source or header names either macro, so rows that reach the headers through another header see the same text; both headers' static asserts carry
fixed numbers, so the moved lines do not change their names.

**Copies.** `logs/ALLCOPIES.txt`: 10 copies of landed homes change against HEAD; 8 are IDENTICAL to the home (bytes, relocation names, selection). The other two are not referenced by anything but their own debug records, and each is
comdat_cmp IDENTICAL to the copy a landed row outside this kit already emits (`PK_DEBT.tsv`, checked by the builder's `--pk-debt`; a `// Pick-any:` note in each source):

| Row | Copy | Landed emitter |
|---|---|---|
| 0x00433227 | vector<CCharString>::operator[] 0x00429A79 (HEAD emits the same bytes under a shortened name) | 0x00433273 |
| 0x00770D60 | list<CWeaponTrailEntry>::clear 0x004DA1A4 | 0x00770990 |

0x006C3E80 keeps HEAD's differing copy of 0x0062ED40, unchanged.

**No home changes from strong to pick-any.** 0x00433227 and 0x00770D60 were pick-any before; the other rows stay strong.

**EXPECTED_MOVES (6).**
- split_unknown to agree_std: 0x006C4270, 0x00770790, 0x00770990.
- standin to agree_pdb: 0x009CD330.
- split_fixable to agree_pdb: 0x00A778D0.
- split_unknown to agree_descriptive: 0x00A7F830.
Nothing gets worse.

**Tests.** The rows' landed tests, unchanged.

## Left

Both rows stay as at HEAD.

- 0x00DEB000 (CVictimsBrother::DealWithHeroHittingMe). On the shared headers it matches retail only when the destructor of CCountedPointer<CScriptGameResourceObjectMovieBase> is declared only, and then the function
CALLS a movie destructor copy of 25 bytes that is not the home's (0x006E7B80, 66 bytes). With the pointer's destructor visible the copy is the home's, but the last exit is a call instead of the expanded form (590 for 636 bytes; no
`/d2inlT`, `/d2inlS` or `inline_depth` setting gives retail's split). A called differing copy may not be booked, so the row waits for a better body (one T3 line).
- 0x0049B8D0 (CPersistContext::TransferVector<CCharString>) is left for a later kit: the object comparison reads the numbers of its six switch labels as a difference to the copy that the landed 0x00F2D6E0 emits and calls. Selection, size, bytes, the other relocations and the offsets of the six labels are equal.

## Landing

- Queue subject: land: B_SH_RETYPE_1, 15 rows define the PDB name their callers already bind, 6 tracker moves
- Body: 15 rows. Row-local classes give way to the shared headers; a strong made-up body of CTCCameraPointDefinitionBase::TransformVector goes away. Two declaration-only header opt-ins (CFrontEndManager.h, CBankFile.h). No order with other kits.
