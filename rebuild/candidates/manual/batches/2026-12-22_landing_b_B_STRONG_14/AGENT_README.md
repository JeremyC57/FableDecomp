# B_STRONG_14: the entity script records of CEntityRuntimePersistence, the section map of CCodeSectionManager and two engine helpers get their real types

Account B link-first kit (B4, strong-copy rows, group 2: wrong binding). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_STRONG_14.tsv`,
`logs/HAND.tsv`, `logs/edits.patch`). Built at b8320c0978. Gated at 5fe9f02fd3.

**Problem.** The STLport helpers of these families carry made-up names (`CopyBackward_SSymbolInfo18_0052b640`, `SSymbolEntry`, private namespaces) or are reached under one.
A link therefore keeps the callers' names unresolved, or a private copy, and never reaches the rows.

**Fix.** Each row now uses the shared headers (stlport/fable_containers.h, stlport/fable_map.h, engine/CArray.h, engine/NThingManager_CEntityRuntimePersistence.h, engine/CCodeSectionManager.h,
engine/CEngineTextureMorph.h, engine/CEngineTextureDecal.h) with opt-ins that already exist. No header edit.

**Rows (17).**

| Group | Type and its evidence | Rows |
|---|---|---|
| script records | NThingManager::CEntityRuntimePersistence::CEntityScriptInfo (24 bytes; Ego_r members Script, SaveData, UncompressedSize, Valid) in CArray members of CEntityRuntimePersistence | 0x0052B510 0x0052B640 0x0052BBE0 0x0052BCA0 0x0052BD70 0x0052BFF0 0x0052C150 0x0052C300 |
| their owners | the same class; names of 0x0052C4B0 and 0x005236F0 in Ego_r.pdb and FableWin.pdb | 0x0052C4B0 (~CEntityRuntimePersistence) 0x0052C580 (CArray::DeallocateMemory) 0x005236F0 (Clear) |
| section map | std::map<unsigned long, CCodeSectionManager::CSectionDesc> SectionDesc (Ego_r) | 0x009F0D90 (find) 0x009F0240 0x009F03B0 0x0122A940 |
| engine | CEngineTextureMorph; std::pair<std::pair<long, long>, CEngineTextureDecal> | 0x006CB170 0x00BEF350 |

**Self changes.** SELF_SYMBOLS.tsv has the list. The STLport internals are in no PDB name set, because the PDB builds use Dinkumware; their spelling is the one the shared header emits,
as in the rows landed before. 0x009F0D90: `find` is a member template (`??$find@K@`), as in the other landed tree finds (owner decision D1, 2026-11-03).
0x0052C4B0 was landed as `CKeyedTablePair::~CKeyedTablePair`, a made-up class; its callers 0x00523440 and 0x00524290 bind it by the PDB name already.

**MANIFEST_RELABEL.tsv.** Five rows carry stand-in labels in the manifest: 0x0052B640, 0x0052C150, 0x0052C300, 0x0052C4B0, 0x0052C580.

**One pick-any copy booked as debt (PK_DEBT.tsv).** 0x009F03B0 now emits a copy of `CCharString::operator<` (39 bytes) that differs from 0x009E6530. The row does not call it: nothing
refers to it but its own debug record. Landed 0x009A80B0 emits the identical copy. 

**One copy booked at its retail address (NOHOME_BOOK.tsv).** Six rows of the kit (0x0052B640, 0x0052BCA0, 0x0052BFF0, 0x0052C300, 0x0052C580, 0x005236F0) and landed 0x0052B5E0 and 0x0052BD10 emit the implicit
`CArray<unsigned char>::operator=` (19 bytes, a call of the vector's operator= 0x005295B0). The table bound the name to 0x005295B0, which is wrong: that address is `vector<unsigned char>::operator=`, its own name
at HEAD. The line goes (its witness 0x0052BCA0 now uses the right name). Retail keeps an unreferenced copy at 0x0052AAB0, not a landed row; the copy is booked there. With the wrong line gone, 0x005295B0 moves from
split_pdb_multi to agree_pdb.

**Link order.** Five rows are not listed in LINK_BREAKING_OPEN. A listed row needs each: 0x009F03B0, 0x009F0240 and 0x0122A940 call 0x009F0D90 by its
old name or through a private copy, 0x006CB170 holds a private copy of 0x005BAF28, and 0x005236F0 binds 0x0052BD70 and 0x0052C580 under local names. All other rows are listed.

**Still open.**
- 0x0052BD10 (`std::__copy` of the same records) keeps its self with a made-up class. Landed 0x005248B0 emits a different copy under the right name (101 bytes against 91), so the two must change together.
- 0x006CADE0 waits: landed 0x00728830 and 0x00BEF2B0 emit differing copies of its new self.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`: every row's leaf against its HEAD object, with the renames of LEAFEQ.tsv, and the pick-any copies that differ from retail
(NEQ) at HEAD and now. Every row grades as at HEAD.
**Copies.** `logs/copies.txt`: comdat_cmp of every copy of a home's symbol in a caller of this kit against the home's own object. `logs/strongdef.log`: gate step 6b run alone, which
compares each new self with the copy that every landed definer emits.

**Tests.** `logs/kit_tests.log`. The test texts are the landed ones.
**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_STRONG_14, entity script records, section map and two engine helpers on their real types
- Body: 17 rows. STLport helpers and the members that use them move to the shared headers and the real element types, so homes and callers share one spelling.
