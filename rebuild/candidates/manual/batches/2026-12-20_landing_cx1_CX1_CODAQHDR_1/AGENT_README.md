# CX1_CODAQHDR_1: a guarded, default-off GameCODA SDK opt-in on the shared CCodaBufferQueue header (CODA.h's _CQUEUEDESC, the SDK access with friend CCodaSource, the inline destructor and the private members), and the accessors' second inline text removed

CX1 link-first hand kit (header-only kit (no rows), prerequisite of CX1_CODAQ_1, as CX1_MTYPEHDR_1 was of CX1_MTYPE_1 (coordinator ruling (c), 2026-12-20): CODAQ_1's funclet rows 0x01214F80 / 0x01214F88 include 0x00C3CF40's source, which the header step cannot compile against HEAD headers). Hand-assembled from CX1_CODAQ_1's hdr.patch (`logs/edits.patch`). Built at ce33610904. Gated at 04eb9e4efd: `KIT_CX1_CODAQHDR_1_GATES_PASS` (`logs/land_check.log`).

**Rows (0).** .

**Headers.** engine/CCodaBufferQueue.h, two changes.
- (1) One guarded add-only opt-in FABLE_RETAIL_CCODABUFFERQUEUE_SDK (default off): CODA.h's `_CQUEUEDESC` (guarded by FABLE_CQUEUEDESC_DEFINED) and, in the class, `friend class CCodaSource;`, the SDK's inline `~CCodaBufferQueue() { Release(); }`, GetDesc(_CQUEUEDESC*), the three accessors when FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31 is off, and the private Create / Flush / AddBuffer / Release (the GameCODA SDK 2.10 CodaBufferQueue.obj spellings, AAE). No size assert in this header.
- (2) The inline bodies of IsBufferValid / GetBuffer / GetBufferTime under FABLE_RETAIL_CSALOPENAL_QUEUE_API_PASS31 are removed (main, 2026-12-20): retail has them out of line (0x00C44430 / 0x00C442C0 / 0x00C442D0, called by CSalOpenALVoice::UpdateQueue 0x00C72C40) and the SDK's CodaBufferQueue.obj defines them strong (selection 1), so a header inline is a second text of the same functions. FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31 keeps declaring them. That opt-in's one includer, 0x00C57B60, neither calls them nor emitted a copy: its object stays equal (tried: objeq.sh SYMS_EQUAL / SECTIONS_EQUAL).

**No rows.** The proof is step 4b: every includer of the header is equivalent (0 differ). CX1_CODAQ_1 then puts the nine queue members and their binders on the opt-in with no header change of its own.

**Link items cleared (0).** none (prerequisite of CX1_CODAQ_1).

**Moves (0).** .

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: a guarded, default-off GameCODA SDK opt-in on the shared CCodaBufferQueue header (the SDK members and access, friend CCodaSource, the inline destructor), and the three queue accessors' second inline text removed, 0 rows, 0 tracker moves (CX1 kit CX1_CODAQHDR_1)`
- Body: `A guarded, default-off opt-in on engine/CCodaBufferQueue.h declares the GameCODA SDK 2.10 queue members CX1_CODAQ_1's rows define or call (with CODA.h's _CQUEUEDESC, the SDK's private access and friend CCodaSource, and the inline destructor); the inline IsBufferValid / GetBuffer / GetBufferTime bodies under FABLE_RETAIL_CSALOPENAL_QUEUE_API_PASS31 go, since retail and the SDK have them out of line; no includer's object changes. Built at ce33610904: 0 moves expected (none).`
