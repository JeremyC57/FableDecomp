# B_SCALARREAD_1: opinion deed, CDefIndex and float readers use the homes' names

Account B link-first kit (B4). Built with `respell_batch.py prep / build` of FullDecomp (hand row edits; `logs/B_SCALARREAD_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 5736875a71. Gated at c7e9b5a0ae. It lands after B_CAMERA_ANIMENTRY_1, whose 0x006C9E40 it turns into a thin row. No shared header and no compiler flag changes.

Homes: 0x0040EFB0, 0x00452335, 0x004E8997 (strong at HEAD, pick-any here).

No landed object outside the kit holds a copy under one of these names that differs from its home (outdiff, old and new names).

## 1. What changes

**Problem.** The homes below are right, but their rows or the callers wrote the streams, vectors and traits classes out themselves, so one function had several names. The rows now take the streams from the shared headers and spell the traits classes as FableWin.pdb does.

**Names closed: 9, 4 of them on the original list.** Every landed row binds one spelling: CPersistTraits<COpinionDeed*>::TransferBinaryOut 0x006C5310 and ::TransferBinaryIn 0x006C88D0, CPersistTraits<CDefIndex>::TransferBinaryIn 0x00452335, CPersistTraits<float>::TransferBinaryIn 0x0040EFB0.

**Names that stay open** although a row of the kit binds or defines them. The other callers are outside the kit.

| Name's address | Why |
|---|---|
| 0x004522F4 | 0x004522C6, 0x004569A7, 0x004DE36B |
| 0x004E8997 | 0x004E8987 |
| 0x00404500 | 0x004568BC, 0x0045228F, 0x00456903, 0x00452B4D |
| 0x00442770 | 0x007020D0, 0x00BCD660, 0x0043A380 |
| 0x00993EB0 | 0x0086B210 |

**Rows (20).** 0x006C5310 0x006C7BA0 0x006C88D0 0x006C9E40 0x00452335 0x004522F4 0x005CC1E8 0x004E89F7 0x004E8997 0x0040EFB0 0x00464D23 0x0045DADB 0x0045F360 0x004E6801 0x004E6A9C 0x004ECDAC 0x00830FE0 0x004616D6 0x0046190A 0x00466889

**Names of the rows' own functions.** SELF_SYMBOLS.tsv lists the new ones; the old ones are in `logs/HAND.tsv`. The points to look at:

- 0x004522F4 is CPersistContext::Transfer<CDefIndex>(CDefIndex&), not a member of the lighting manager. Its body is that of the landed Transfer<unsigned long> 0x00431020. 0x004E8997 is CPersistContext::TransferVector<CDefIndex>, with the body of the landed 0x00464841. The PDBs have only the forms with a key, so both names are descriptive (DESCRIPTIVE.tsv).
- 0x006C7BA0, 0x006C88D0 and 0x006C9E40 become thin rows of the unit of 0x006C5310: one class, one object in FableWin.pdb.
- The seven GFSerialiseMapBinaryIn rows and 0x00464D23 call 0x0040EFB0 by its FableWin.pdb name.

**Thin rows.** 0x006C7BA0, 0x006C88D0 and 0x006C9E40 include the source of 0x006C5310.

## 2. Copies, tests, checks

**Copies that differ from a home that the kit does not change (NEQ).** One: CPersistContext::Transfer<float> 0x00431061 in 0x00830FE0, unused, as at HEAD.

The copy of 0x006C88D0 in 0x006C9E40, used and different at HEAD, is gone: both functions stand in one unit.

**Models that stay in a row.** Every class model that `local_models.py` finds in the staged row sources. All are at HEAD.

| Models | Rows |
|---|---|
| CDataOutputStream, CDefIndex, CPersistContext, CPersistContext_TransferableComponent, CPersistContext_TransferableComponentGenericType, CPersistTraits | 0x005CC1E8 |

**Tests.** 0x004522F4 has a new test. All others keep theirs. `logs/kit_tests.log`.

**Call targets.** Every call and data reference of the 20 functions was compared with retail before the build: 162 references, no wrong target.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`.

**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_SCALARREAD_1, opinion deed, CDefIndex and float readers use the homes' names
- Body: 20 rows. The binary readers and writers of COpinionDeed*, CDefIndex and float bind one spelling each; 0x004522F4 is CPersistContext::Transfer<CDefIndex>.
