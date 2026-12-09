# 0x009C8C00 NGameText::CDataBank::NotifyEntryAdded (agent B13B run 2)

State: matched (RELOCATION_MATCH), 469 bytes, `ret 0xc`, stock flags.
Name: the catalog's "vfunc_12" is ?NotifyEntryAdded@CDataBank@NGameText@@MAEXKKABV?$CArray@D@@@Z (Ego_r.pdb + FableWin.pdb; NAME_FIXES.tsv).
Source: r2/final.cpp (= r2/v6.cpp + header comments; copy in differ/009c8c00.cpp). Test: r2/final_test.cpp PASS; mutant r2/mut_test.cpp
(base notification moved outside the read-only test) FAILs.
Hand-back: payload.json + oracle.tsv via addmatch.py; strict vland (STRICT_HEADERS, overlay hdr/) RELOCATION_MATCH PASS, no WARN / RELOC_.
Pick-any (pk_all/one.py ROWLEN=469): 14 EQ / 0 NEQ (both checkers), incl. this TU's own COMDATs 0x009CA4C0, 0x009CA500, 0x009CA530,
0x009CA950, 0x009CABC0, 0x009CAC00, 0x009CB4E0, 0x009CB5C0, 0x009CB740, 0x009CB790.

## What made it match (symptom -> source form)
1. Ported off the hand646 local model onto shared headers (GetPGroupEntry 0x009C8890's define recipe + engine/CMemoryDataInputStream.h):
   the old global ecx/edx/eax scratch-register rotation vanished with the real types (v1: text arm byte-equal).
2. Overlay opt-in FABLE_RETAIL_NGAMETEXT_CDATABANK_NOTIFYENTRYADDED (hdr/engine/NGameText_CDataBank.h): TextEntryBuffer +0x1EC /
   GroupEntryBuffer +0x1F8 typed as CArray<CDataBankTextEntry> / CArray<CDataBankGroupEntry> (Ego_r), the protected override, and
   FableWin's CDataBankTextEntry(long) ctor. Asserts unchanged (pin_asserts: 0 to pin).
3. Narrator list: retail calls the ONE-argument resize 0x0049B760 (`push edi`) -> STLP_VECTOR_RESIZE_ONE_DECL (first ONE_OUTOFLINE,
   which matched the leaf but emitted NEQ resize / erase copies).
4. Group push_back expanded in ours, called in retail -> the datatype arms as an else-if chain (c2 rates later arms colder;
   GOTCHAS wf4/wf9). FableWin's later text uses separate ifs; retail's machine code cannot tell them apart otherwise. /Og had no effect.
5. Pick-any copies: STLP_VECTOR_OVERFLOW_OUTOFLINE; __destroy_aux noinline __fastcall; the non-POD uninitialized copy / fill plain
   inline __fastcall so c2's budget expands the group overflow's prefix copy + fill and calls the suffix copy (0x009CA530) while the
   text overflow calls all three (as retail); and NOT CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES (it made __destroy_aux call Delete twice).
- Observation (cause not isolated): with the shared headers the pushed temporaries' CIVCountedPointer destructor tests are absent, as in
  retail, so no special form was needed. hand646 recorded the opposite with its own real-pointer local model (493 bytes, the dtor tests
  survive); what differs between the two models was not investigated.

## Grades (fg.py)
b0 hand646 DIFFER(469v469) 11 hunks; v1 DIFFER(549v469) (regraded once for the full listing); v2 DIFFER(533v469); v2 + /Og same;
v3 RELOCATION_MATCH; v4 RELOCATION_MATCH; v5 RELOCATION_MATCH; v6 RELOCATION_MATCH. 9 grades.

## Doubts
- FABLE_RETAIL_CMESHDATABANK_NOTIFY_ENTRY and FABLE_RETAIL_CHUNK_READER_PASS29 are other rows' opt-in names used only for the gate they
  hold (CBankFile::IsReadOnly; fastcall __uninitialized_fill_n). The coordinator may prefer dedicated names.
- `else if` arms are inferred from the inliner evidence (both forms are the same machine code otherwise).
