# B_REVERB_2: the reverb parts' base class is GameCODA's CReverbDspProcessor, one unit instead of four local models

Account B link-first kit (B7, second of three reverb kits, after B_REVERB_1). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_REVERB_2.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at fa48c665c6. Gated at fa48c665c6.

**Problem.** The base class of every reverb part (table 0x012BF050) stood under the descriptive name CVtable_012bf050, modelled again in each of twenty-four rows. Its shared kernel object and reference count had three more names (CDspObject::s_pOps, CVtable_012bf050::s_pSharedTable, CVtable_012BF050::s_pSharedTable). A caller of the constructor or destructor could not be linked with GameCODA's own rows, which use the real names.

**Ground.** GameCODA SDK 2.10, CODAApi.lib, ReverbDspModule.obj defines CReverbDspProcessor:
- 0x00C74420 constructor, 0x00C74450 destructor, 0x00C74480 scalar deleting destructor: the same bytes as the SDK's.
- 0x00C74360 `CreateProcessor`: the same work. Retail has an EH frame that the 2.10 release object lacks.
- 0x0143CCDC `m_pDSP` and 0x0143CCE0 `m_iDSP_ResourceCount`: the names landed rows have already.

The SDK's order in the object is retail's order. So 0x00C74360 now holds the whole unit, and 0x00C74420, 0x00C74450 and 0x00C74480 are Option S rows of it.

**Rows.**
- Four rows of the unit, on engine/CReverbDspProcessor.h and engine/CReverbFnsSSE.h with existing opt-ins.
- Twenty-four rows of the parts and of the engine drop their local model of the base class and include engine/CReverbDspProcessor.h. Their own names stay; GameCODA's names for the parts and for the engine come in B_REVERB_3.
- One of the twenty-four is the deleting destructor 0x00C75A00. It stays a row of its own, pick-any as at HEAD, with the bytes and the callees of HEAD: in the exe it calls 0x00C6A340, the destructor the source binds, and slot 0 of the class table 0x012BF080 is its address. Without it the kit would leave a binder of the old names of the constructor and the destructor.
- Nine unwind funclets of these rows. Their source is one include of the parent; only the first comment line changes, which named a wrong parent. The self line of 0x012167D0 becomes the parent's new name; SELF_MULTI_OK.tsv allows the shared symbol, as in B_LOGICERROR_1.

**Names.** One source, the SDK (`one-source:gamecoda-sdk` in DESCRIPTIVE.tsv).

**Class tables.** `??_7CReverbDspProcessor@@6B@` = 0x012BF050, one slot, the scalar deleting destructor 0x00C74480. The address was bound as a class table at HEAD under the old class name. The old tables are gone (VT_GONE.tsv).

**Copies.** `logs/ALLCOPIES.txt`. Step 6b compares 0 landed copies outside the kit: 0 are IDENTICAL to their homes.

**Homes.** No home changes between strong and pick-any.

**Seen, not changed.** 0x00C6A8B0 binds the two variables under the private names Backend_0143ccdc and CacheEnabled_0143cce0.

**EXPECTED_MOVES (7).**
- agree_unverified to agree_descriptive: 0x00C74360.
- standin to agree_descriptive: 0x00C74420, 0x00C74450, 0x00C74480.
- agree_unverified to agree_std: 0x012167D0.
- - to agree_unverified: 0x012167DB.
- split_unknown to agree_descriptive: 0x012BF050.
Nothing gets worse.

**Tests.** Unchanged (`logs/kit_tests.log`). None includes its row.

## Landing

- Queue subject: land: B_REVERB_2, the reverb parts share GameCODA's CReverbDspProcessor and its four functions are one unit, 37 rows
- Body: 37 rows, four of them renamed with one source, 24 local models of the base class gone, nine funclets with corrected parent names. No header edit. After B_REVERB_1. B_REVERB_3 follows.
