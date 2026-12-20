# CX1_MTYPEHDR_1: two guarded, default-off opt-ins on the DirectShow CMediaType and CDynamicOutputPin headers (mtype.h's Set overloads, amfilter.h's ChangeOutputFormat / ChangeMediaType), with both size asserts pinned at their old lines

CX1 link-first hand kit (header-only kit (no rows), prerequisite of CX1_MTYPE_1 (coordinator ruling (c), 2026-12-20)). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_MTYPEHDR_1.tsv`, `logs/edits.patch`). Built at f8874cf311. Gated at f8874cf311: `KIT_CX1_MTYPEHDR_1_GATES_PASS` (`logs/land_check.log`).

**Rows (0).** .

**Headers.** engine/CMediaType.h: FABLE_RETAIL_CMEDIATYPE_SET declares long Set(const CMediaType&) / long Set(const _AMMediaType&) (strmbase vendor-proof ?Set@CMediaType@@QAEJABV1@@Z 0x00CB2020 and ?Set@CMediaType@@QAEJABU_AMMediaType@@@Z 0x00CB1E50). engine/CDynamicOutputPin.h: FABLE_RETAIL_CDYNAMICOUTPUTPIN_CHANGEOUTPUTFORMAT declares ChangeOutputFormat(const _AMMediaType*, REFERENCE_TIME, REFERENCE_TIME, double) / ChangeMediaType(const CMediaType*) (vendor-proof 0x00CAC4A0 / 0x00CAB990). Both blocks are default-off and add declarations only; each class's FABLE_STATIC_ASSERT is pinned with FABLE_STATIC_ASSERT_AT at its old line (27 / 42, the pin_asserts.py form), so every includer keeps its typedef name and preprocessed text.

**No rows.** The proof is step 4b: every includer of the two headers is equivalent (0 differ). CX1_MTYPE_1 then puts 0x00CB2020 and 0x00CAC4A0 on these opt-ins with no header change of its own (its funclet row 0x012170E0 includes 0x00CAC4A0's source, which the header step cannot compile against HEAD headers: coordinator follow-up).

**Link items cleared (0).** none (prerequisite of CX1_MTYPE_1).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (0).** .

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: two guarded, default-off opt-ins on the DirectShow CMediaType and CDynamicOutputPin headers (mtype.h's Set overloads, amfilter.h's ChangeOutputFormat / ChangeMediaType), with both size asserts pinned at their old lines, 0 rows, 0 tracker moves (CX1 kit CX1_MTYPEHDR_1)`
- Body: `Two guarded, default-off opt-ins on engine/CMediaType.h and engine/CDynamicOutputPin.h declare the DirectShow members CX1_MTYPE_1's rows define or call, and pin both size asserts at their old lines; no includer's text changes. Built at f8874cf311: 0 moves expected (none).`
