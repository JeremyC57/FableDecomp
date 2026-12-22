# B_SH_TREEIT_2: the operator++ of eight map iterators gets its STLport name, together with the eight insert functions that call it

Account B link-first kit (B4; sheet TREEIT_INC, checked at 5af3fec296). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_SH_TREEIT_2.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 261becd677. Gated at 09e9b4a512.

**Problem.** The eight homes are landed as `CRetailTreeIterator::Increment`. The landed hinted `insert_unique` of each tree already binds the STLport name, so a link leaves the call open.

**Fix.** Each home gets the name its caller binds. Both are explicit instantiations of stlport/fable_map.h now.

| Tree (key, value) | operator++ (home) | hinted insert_unique (caller) |
|---|---|---|
| void*, CRGBColour | 0x004C1C70 | 0x004C4D50 |
| void*, CBulletTimeManager::CBulletTimeInfo | 0x004C63B0 | 0x004C6BC0 |
| ETableSprites, CCountedPointer<CComponent> | 0x00553040 | 0x00553C50 |
| long, CCountedPointer<CTexture> | 0x00565680 | 0x00568AD0 |
| long, unsigned long | 0x005E8980 | 0x005E93E0 |
| CHeroLogBookEntry::ECategory, CComponent* | 0x00612A40 | 0x00617520 |
| long, pair<long,long> | 0x00612B80 | 0x00617D50 |
| CThing*, float | 0x007E8EA0 | 0x007E9DE0 |

**Why this is not part of B_SH_TREEIT_1.** Each caller had a row-local iterator whose `operator++` is a 12-byte call of `_M_increment`; retail's is 62 bytes with the step expanded. The caller refers to that copy, so a home with the right name would stand beside a different copy that a link can pick (step 6b stops on it).
The callers have to change in the same kit as the homes. The trees of B_SH_TREEIT_1 do not have this problem, and the two kits share no row, so either can land first.

The bodies of the eight steps are the same bytes in every tree; the caller's tree gives the element type. STLport names are in no PDB set (both PDBs are Dinkumware builds). No name of a caller changes. No shared header is edited.

**Copies.** The callers take the existing FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY / _INCREMENT_SIZE_BODY_PASS27, so the `_Rb_global<bool>` steps 0x004294E2 and 0x004292C0 that they emit equal retail. `logs/copies.txt` (kit rows), `logs/definers.txt` (landed definers outside the kit).
Of the landed copies outside the kit, 0x004C4430, 0x004C6B60, 0x00618DE0 and 0x007E9D80 hold a 20-byte form that differs from the home. Nothing in those objects refers to it, it is there at HEAD, and the rows are not edited.

**Link order.** The eight homes are in LINK_BREAKING_OPEN; the eight callers are here because their copies differ.

**Homes that change from strong to pick-any.** A template member is a pick-any COMDAT; the stand-ins were ordinary member functions.
Homes: 0x004C1C70, 0x004C63B0, 0x00553040, 0x00565680, 0x005E8980, 0x00612A40, 0x00612B80, 0x007E8EA0.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`: every row's leaf against its HEAD object, and the pick-any copies that differ from retail (NEQ) at HEAD and now.

**Tests.** `logs/kit_tests.log`. The landed tests are unchanged. **Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_SH_TREEIT_2, operator++ of eight map iterators gets its STLport name
- Body: 16 rows. Eight iterator steps no longer have a stand-in name; the eight hinted insert rows that call them move to the shared map header.
