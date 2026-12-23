# B_SUBEVENT_1: the bank processor's sub-event name gets its class: six rows and three unwinding rows, one new row

Account B link-first kit (B7). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_SUBEVENT_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at ced7621ab8, on one throwaway commit that held only the new header libpk/CSubEventName.h and the `/EHsc` flags of three thin rows (the builder reads both from a commit; the commit was never pushed and is dropped; pre-checks and gate run on plain FullDecomp, `CATALOG_EDITS.tsv` carries the flags). Gated at 45567bd8e1.

**Problem.** `CBankProcessor::AddEvent` 0x00C2E8D0 and `AddSubEvent` 0x00C2E960 test a copy of the event's name. At HEAD that copy is a plain `CString`, and the test is a free function with a different name in its home row and in its callers. In retail the unwinding code of the two functions, 0x01213C2C and 0x01213C3E, destroys the copy through 0x00C2EBA0, a jump to `CString::~CString` 0x00C0BA40; at HEAD our objects name 0x00C0BA40 there.

**Form.** The copy is an object of a small class over `CString`, with an inline destructor: the functions expand it on their normal path (a direct call of 0x00C0BA40), and only the unwinding code uses the function itself. Unwinding code of a plain `CString` jumps to 0x00C0BA40, for example 0x01214E30.
Option S: 0x00C2E8D0 holds the unit; 0x00C2E960 0x00C2ECD0 0x00C2ED20 0x00C2EBA0 and the new row 0x00C2E0A0 are thin rows of it.

| Row | At HEAD | Kit |
|---|---|---|
| 0x00C2ECD0 | IsSubAnimationName(const CString&), called as IsSubEventName | CSubEventName::IsSubEvent() const |
| 0x00C2ED20 | StripSubAnimationSuffix(CString&) | CSubEventName::RemoveSuffix() |
| 0x00C2EBA0 | ForwardCall_00c2eba0 (link-only stand-in) | CSubEventName::~CSubEventName() |
| 0x00C2E0A0 | no row | CSubEventName::CSubEventName(const CString&) |
| 0x00C2E8D0, 0x00C2E960 | CBankProcessor::AddEvent, AddSubEvent | the same names |
| 0x01213C2C 0x01213C3E 0x01213C46 | unwinding rows of the two | sources unchanged; the first two now call 0x00C2EBA0 |
| 0x01212100 | unwinding row of 0x00C196A0, includes its file | only the comment line `// Flags: /O2 /Oy /W3 /EHsc` is added, the flags that the catalog has already; its self_symbols.tsv line, which still has an older name of the parent, takes the parent's present name (`SELF_MULTI_OK.tsv` has the pair) |

**What is proven and what is not.**
- 0x00C2EBA0 belongs to the class: it destroys the local of both functions.
- 0x00C2ECD0 very likely: it gets the local in ecx and takes no stack argument.
- 0x00C2ED20 very likely: it stands next to 0x00C2ECD0, and 0x00C2E960 holds the same steps expanded. It has no caller.
- 0x00C2E0A0 likely: it has no caller; it is the first function of the bank processor's run and the only copy of this body in Fable.exe that calls 0x00C0DAB0.
- The class name and the method names are descriptive: no PDB lists a libpk class and no string of Fable.exe gives them. "SubEvent" is Lionhead's word: `LHA::CLoadBankOptions::AllowSubEventDecoding` and `LHA::CEventTriggers::GetSubEventCount` in Ego_r.pdb and FableWin.pdb. "SubAnimation" in the old names was wrong.
- That the class derives from `CString` is not proven: one `CString` member gives the same bytes.
- One source file for the unit is likely, not proven (libpk has no PDB).

**LEAFEQ_SITE.tsv.** The unwinding rows 0x01213c2c, 0x01213c3e and 0x01213c46 each have one line there. HEAD's objects name `CString::~CString` 0x00c0ba40 both in the body of the parent and in its unwinding code; retail calls 0x00c0ba40 in the body and jumps to 0x00c2eba0 in the unwinding code. 0x01213c46 is the second unwinding function of 0x00C2E960 and stands in one section with 0x01213c3e, so it needs the line too.

**Destructor.** Written out in the class body with an empty body, `~CSubEventName() { }`.

**Option +0x76.** `CBankProcessor` +0x76 is `AllowSubEventDecoding`: 0x00C08EA5 copies it from the load options (+0x0A) to the bank settings (+0x0E), 0x00C16D2E from there to the processor. The kit names it `m_bAllowSubEventDecoding`.

**0x00C196A0 `CObjectMap::Find`, the point left open by B_STRONG_31B.** The row loses its local `CString`, `CItemDispatcher` and `CNamedSet` and uses engine/CString.h, libpk/CItem.h and libpk/CBankProcessor.h. Its object keeps all functions, bytes and callees. `SScopeRecord` and `CObjectMapOwner` stay local, no header has them. 0x00C19680 and the unwinding row 0x01212100 include this file; their sources are not edited.

**New header.** libpk/CSubEventName.h, the class.

**Shared headers.** Three add-only opt-ins, off by default. The first two are defined only by 0x00C2E8D0 (and so by the rows that include it), the third only by 0x00C196A0:
- engine/CString.h `FABLE_RETAIL_CSTRING_ASSIGN_SETAT`: declares `operator=(const CString&)` 0x00C0C0C0, `SetAt` 0x00C0C970 and `SafeStrlen` 0x00C0BCC0 (the last one where the two older opt-ins do not declare it).
- libpk/CBankProcessor.h `FABLE_RETAIL_CBANKPROCESSOR_ADDEVENT`: declares `AddEvent`, `AddSubEvent` and the copy constructor of `CEventRecord` 0x00C3B710, and names the byte +0x76. Size and offsets are the same; the static asserts of that header carry fixed line numbers, engine/CString.h has none.
- libpk/CBankProcessor.h `FABLE_RETAIL_CNAMEDSET_FINDBYHASH`: declares `CNamedSet::FindByHash` 0x00C10120 and the class CNamedEntry that it returns.

The owner's file loses its local models of CString, CEventRecord and CBankProcessor.

**Homes.** Strong -> pick-any: 0x00C2EBA0, as the in-class destructor. No landed object outside the unit has a copy of it. The other homes stay strong. The new row is pick-any (in-class constructor); no landed object has a copy.

## Copies
`logs/ALLCOPIES.txt`: the copies of landed homes in the unit are all IDENTICAL. Step 6b compares 0 landed copies outside the kit: 0 are IDENTICAL to their homes.

**Table.** `TABLE_CHANGES.tsv`: `?IsSubEventName@@YI_NABVCString@@@Z`, `_ForwardTarget_00c0ba40` and `_ForwardCall_00c2eba0` go with their last binder.

**Catalog.** `CATALOG_EDITS.tsv`: 0x00C2ECD0, 0x00C2ED20 and 0x00C2EBA0 get the owner's `/EHsc`; they compile the owner's file.

**New row.** `NEW_ROWS.tsv` adds 0x00C2E0A0, 19 bytes, `manifest=add`; its line in manifest-gaps.tsv stays.

**Tests.** The tests of 0x00C2E8D0, 0x00C2E960, 0x00C2ECD0, 0x00C2ED20 and 0x00C2EBA0 compile the row's own source now, with small stand-ins for the callees. They keep every check of the old tests, which held a copy of the code, and add: the record's values reach the trigger, every string copy is destroyed, +0x76 is the option's place, one character is written by the cut, the destructor runs once on the same object. The old test of 0x00C2EBA0 checked nothing. The tests of the unwinding rows are unchanged. The new row has a test of its own. `logs/kit_tests.log`: the new row is read from NEW_ROWS.tsv, because the catalog has no entry for it yet.

**Left.** 0x00C17640 0x00C16D90 0x00C17400 0x00C16F00 use the older name `m_option76` for the same byte (another opt-in of libpk/CBankProcessor.h), and the local models of 0x00C2E0C0 and 0x00C2E140 have it too.

**EXPECTED_MOVES (4).**
- split_unknown to agree_unverified: 0x00C0BA40.
- - to agree_descriptive: 0x00C2E0A0.
- generated_linkonly to agree_descriptive: 0x00C2EBA0.
- split_unknown to agree_descriptive: 0x00C2ECD0.
Nothing gets worse.

## Landing

- Queue subject: land: B_SUBEVENT_1, the bank processor tests sub-events through a small string class of its own, whose destructor 0x00C2EBA0 the unwinding code calls, 11 rows
- Body: 6 rows and 3 unwinding rows edited, one comment line in the unwinding row 0x01212100, 1 new row 0x00C2E0A0, 0x00C196A0 on the shared libpk headers, three descriptive names corrected, three add-only opt-ins (one in engine/CString.h, two in libpk/CBankProcessor.h), three catalog flags, five tests that now run the row's own source. New header libpk/CSubEventName.h. After B_STRONG_31B.
