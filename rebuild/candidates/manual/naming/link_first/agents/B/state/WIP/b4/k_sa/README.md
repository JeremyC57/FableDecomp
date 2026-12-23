# B_SALREVERB_1: CSalOpenALReverb's class table and the two destructors under it get their SDK names

Account B link-first kit (B4; sheet SALREVERB). Built with `respell_batch.py prep / build` (hand row edits; `logs/B_SALREVERB_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__. Gated at __GATED__.

**Problem.** The functions of the class with the vftable 0x012BEDF4 are landed under stand-ins and a made-up class CAudioContextEAX, so the table and the destructor chain bind names that nothing defines.
Slot 5, CSalOpenALReverb::Update 0x00C71870, was already right.

**Names.** GameCODA SDK 2.10 CODAApi.lib (SalOpenALReverb.obj, SalBaseReverb.obj) and engine/CSalOpenALReverb.h. Two names are not symbols of the SDK: ~CSalOpenALReverb 0x00C71CF0 (implicit there) and CSalReverb::Release 0x00C6AC00 (below). No PDB has these classes, so every name has a line in descriptive_names.tsv (DESCRIPTIVE.tsv).

| Row | Name | Evidence in retail |
|---|---|---|
| 0x00C71CD0 | CSalOpenALReverb deleting destructor | slot 0 of 0x012BEDF4; calls 0x00C71CF0 and the free hook 0x00C3C370 |
| 0x00C71730 | CSalOpenALReverb::Create | slot 1; the SDK body is the same |
| 0x00C71820 | CSalOpenALReverb::Release | slot 2; the SDK body is the same |
| 0x00C6AC10 | CSalReverb::IsSoftware | slot 3; inherited, the SDK table holds this name |
| 0x00C540E0 | CSalReverb::AddSwInput | slot 4; inherited, the SDK table holds this name |
| 0x00C71740 | CSalOpenALReverb::Process | slot 6; pure in both base tables |
| 0x00C71750 | CSalOpenALReverb::GetFrame | slot 7, by position: the SDK body copies without the clamp |
| 0x00C71CF0 | CSalOpenALReverb::~CSalOpenALReverb | stores 0x012BEDF4 |
| 0x00C71710 | CSalOpenALReverb::CSalOpenALReverb | calls 0x00C6AD70, then stores 0x012BEDF4 |
| 0x00C6AC50 | CSalBaseReverb::~CSalBaseReverb | called by 0x00C71CF0, 0x00C54110 and the deleting destructor 0x00C6AD90 |
| 0x00C6AD70 | CSalBaseReverb::CSalBaseReverb | stores 0x012B95C4; called by 0x00C71710 and 0x00C54090. Symbol in SalBaseReverb.obj |
| 0x00C6AD90 | CSalBaseReverb deleting destructor | slot 0 of 0x012B95C4. Symbol in SalBaseReverb.obj |
| 0x00C6ABF0 | CSalReverb::Create | slot 1 of 0x012B95A8 and 0x012B95C4. Symbol in SalBaseReverb.obj, in both base tables there |
| 0x00C6AC00 | CSalReverb::Release | slot 2 of 0x012B95A8 and 0x012B95C4. Name of the derived classes' overrides in the same slot (0x00C54170, 0x00C71820); the SDK has no body for the base class, its slot is pure there |
| 0x00C540F0 | CSalBaseReverb::GetFrame | slot 7 of 0x012B95C4 and 0x012B89C8. Symbol in SalBaseReverb.obj, last slot of the class's table |

**Why the base class is in the kit.** The constructor 0x00C71710 calls 0x00C6AD70. That row was landed as SetCapacity of a made-up CSimpleMemoryPool, and 0x00C54090 called it ??0CAudioContextBase, so the true name would have been the third for one address. The row now is the constructor and emits the table 0x012B95C4, which needs the four other names.
0x00C54090 takes CSalBaseReverb of the shared header as its base, for that one call; the rest of the row is as at HEAD and goes to a later kit (`// Leaf:` line because the generated destructor of its class is the larger function now). The funclet row 0x01216100 includes it.

**Caller.** 0x00C55F00 CSalOpenAL::CreateReverb keeps the name it got in NE3_NR6_D. It made its object from a class of its own, CAudioContextEAX, and so called the constructor under a name that nothing defines now; it is `new CSalOpenALReverb` on the shared header.

**Shared header** engine/CSalOpenALReverb.h, three add-only opt-ins, off by default, no layout change.
- FABLE_RETAIL_CSALREVERB_INLINE_DTOR: an inline empty ~CSalReverb in place of the declaration, set by 0x00C6AC50 only. Retail calls nothing there and stores only the CCodaObjectBase table.
- FABLE_RETAIL_CSALBASEREVERB_CTOR and FABLE_RETAIL_CSALOPENALREVERB_CTOR: constructor declarations, set by 0x00C71710; 0x00C6AD70 and 0x00C54090 set the first, 0x00C55F00 the second.

**0x00C6AC50 stays a written, out-of-line destructor** and a strong home, as it is landed. The 7 bytes do not show whether retail declared it: nothing is called before the inlined base destructor, so the store of the class's own table is dead, and the written and the implicit form give the same bytes.

**Funclet rows.** 0x01216100 includes 0x00C54090 and 0x01216230 0x00C55F00; they get comment lines only (`// Leaf:`, `// Flags:`), but their objects change, so they are owner rows here. The unwind funclet of 0x01216230 now calls CCodaObjectBase::operator delete, which is what retail calls (0x01216234 -> 0x00C33100, landed); it was the operator of the made-up class. That of 0x01216100 now calls ~CSalBaseReverb 0x00C6AC50, as retail does. 0x01216730 includes 0x00C71CF0 and is outside the kit, no edit. `logs/inc_tests.log`.

**Class table.** The class has no type descriptor. The class-table check reads 0x012BEDF4 through its landed binding, which this kit moves: HEAD binds the address as ??_7CAudioContextEAX@@6B@, the kit as ??_7CSalOpenALReverb@@6B@ (the BINDING_BY_KIT line). The constructor stores it at 0x00C71718, the destructor at 0x00C71D0F. The constructor 0x00C6AD70 does the same for 0x012B95C4, ??_7CSalBaseReverb@@6B@ (__VT95C4__). All eight slots equal retail in 0x00C71CD0, 0x00C71710 and 0x00C71CF0, and the CCodaObjectBase table 0x012B5868 in 0x00C6AC50. The tables that HEAD's objects hold under the stand-in names ??_7T and ??_7CAudioContextEAX are gone; both are the same two retail tables.

**0x00C71CD0** is an include row of the constructor 0x00C71710, 0x00C6AD90 of 0x00C6AD70 (Option S, OPTION_S.tsv), because VC7.1 emits the deleting destructor beside the vftable. 0x00C71750 reads the mix block through the header's `int*`; its bytes are unchanged.

**The other tables of the hierarchy.** CSalReverb is one shared class for all of them; later rows can use it. Bold: in this kit. CSalSwReverb's names are for a later kit:

| Slot | 0x012B95A8 CSalReverb | 0x012B95C4 CSalBaseReverb | 0x012B89C8 CSalSwReverb |
|---|---|---|---|
| 0 deleting destructor | 0x00C6AC30 | **0x00C6AD90** | 0x00C54780 |
| 1 Create | **0x00C6ABF0** CSalReverb | **0x00C6ABF0** CSalReverb | 0x00C547A0 CSalSwReverb |
| 2 Release | **0x00C6AC00** CSalReverb | **0x00C6AC00** CSalReverb | 0x00C54170 CSalSwReverb |
| 3 IsSoftware | **0x00C6AC10** | **0x00C6AC10** | 0x00C54100 CSalSwReverb |
| 4 AddSwInput | **0x00C540E0** | **0x00C540E0** | **0x00C540E0** |
| 5 Update | pure | pure | 0x00C54190 CSalSwReverb |
| 6 Process | pure | pure | 0x00C546E0 CSalSwReverb |
| 7 GetFrame | none | **0x00C540F0** CSalBaseReverb | **0x00C540F0** CSalBaseReverb |

**Link order.** Eleven of the fifteen name rows are in LINK_BREAKING_OPEN; 0x00C55F00 is here as the caller of the constructor. 0x00C71730, 0x00C71750, 0x00C71820 and 0x00C6ABF0 are here because the two constructors emit the tables, which would otherwise name them without a home.

**Homes that change from strong to pick-any.** VC7.1 emits the deleting destructor as a pick-any COMDAT.
Homes: 0x00C71CD0, 0x00C6AD90.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`: every row's leaf against its HEAD object. **Copies.** `logs/copies.txt`.

**Tests.** `logs/kit_tests.log`. The landed tests are unchanged. **Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_SALREVERB_1, the class tables of CSalOpenALReverb and its base CSalBaseReverb get their SDK names
- Body: 19 rows. The slot functions, constructors and destructors of CSalOpenALReverb and CSalBaseReverb no longer have stand-in names; the deleting destructors are include rows of the constructors, and CreateReverb makes the real class.
