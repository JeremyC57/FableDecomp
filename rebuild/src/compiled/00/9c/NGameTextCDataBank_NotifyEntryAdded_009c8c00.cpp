// NGameText::CDataBank::NotifyEntryAdded(unsigned long datatype, unsigned long index, const CArray<char>& info_buffer) -- while the
// text bank is being built (read-only bank file): grows the entry table to cover `index`, then records the entry: datatype 0 a text
// entry (narrator index from the data), 1 a group entry, 2 the narrator list (a count, then that many null-terminated names); then
// the base notification.
// Leaf: ?NotifyEntryAdded@CDataBank@NGameText@@MAEXKKABV?$CArray@D@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009C8C00, 469 bytes, `ret 0xc`; vtable 0x0129B4D4 slot 12 (catalog placeholder "vfunc_12").
// Name: Ego_r.pdb + FableWin.pdb ?NotifyEntryAdded@CDataBank@NGameText@@MAEXKKABV?$CArray@D@@@Z (protected virtual).
// Shape: FableWin 0x02F73930 (lib_text_bank.obj, FableWin.pdb module 1232: datatype, index, info_buffer; narrator_index; info_stream,
//   narrator_count, c1); its asserts and CScopedMemTrackingID are later-build debug code with no retail bytes.
// Grade: RELOCATION_MATCH (469 bytes, stock /O2 /Oy /W3).
// Callees: vector<CDataBankEntry*>::_M_insert_overflow 0x009CA950 (push_back expanded), vector<CDataBankTextEntry>::push_back 0x009CB740 /
//   vector<CDataBankGroupEntry>::push_back 0x009CB790 (called), CMemoryDataInputStream(const void*, unsigned long) 0x00994930,
//   CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 (ReadULONG's slow path), vector<CCharString>::resize(size_type) 0x0049B760,
//   CMemoryDataInputStream::ReadNullTerminatedString 0x00995D30 (direct call on the local), CCharString::operator= 0x0099EFB0,
//   ~CCharString 0x0099EAE0, ~CDataStream 0x00993B10 (the stream's dtor chain), CBankFile::NotifyEntryAdded 0x009CBC20.
// Shape: the datatype arms are an else-if chain. As separate ifs (FableWin's later text) c2 rates the group arm hotter and expands
//   vector<CDataBankGroupEntry>::push_back there; retail calls it (GOTCHAS wf4/wf9: site frequency drives the inliner).
//   The text / group entries are pushed as temporaries (FableWin: ctor, push_back, dtor); their CIVCountedPointer dtors fold away.
// Opt-ins: overlay FABLE_RETAIL_NGAMETEXT_CDATABANK_NOTIFYENTRYADDED (engine/NGameText_CDataBank.h: the two entry buffers typed, the
//   override, FableWin's CDataBankTextEntry(long)); FABLE_RETAIL_CMESHDATABANK_NOTIFY_ENTRY for CBankFile::IsReadOnly (FableWin calls it);
//   FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL (retail calls the one-argument resize; its copy is another row's); pick-any copies of this TU
//   (0x009CA4C0 / 0x009CA500 / 0x009CA530 / 0x009CABC0 / 0x009CAC00 / 0x009CB4E0 / 0x009CB5C0 / 0x009CB740 / 0x009CB790 all equal):
//   STLP_VECTOR_OVERFLOW_OUTOFLINE, the non-POD __uninitialized_copy / __uninitialized_fill_n plain inline __fastcall
//   (STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26; CHUNK_READER_PASS29 used for its fastcall fill_n only: c2's budget then expands the group
//   overflow's prefix copy and fill and calls the rest, as retail), STLP_DESTROY_AUX_NOINLINE_FASTCALL. No RELEASE_DELETES: the default
//   pointee Release gives retail's single Delete in __destroy_aux.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_NGAMETEXT_DATABANK_GROUPTEXT
#define FABLE_RETAIL_NGAMETEXT_GETPGROUPENTRY
#define FABLE_RETAIL_NGAMETEXT_CDATABANK_NOTIFYENTRYADDED
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CMESHDATABANK_NOTIFY_ENTRY
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_MAKEFREESPACE
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_CHUNK_READER_PASS29
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#include "fable_string.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CMemoryDataInputStream.h"

namespace NGameText {
void CDataBank::NotifyEntryAdded(unsigned long datatype, unsigned long index, const CArray<char>& info_buffer)
{
    if (IsReadOnly()) {
        while (index >= Entries.size())
            Entries.push_back(0);
        if (datatype == 0) {
            long narrator_index = *(const long*)info_buffer.GetAsCArray();
            TextEntryBuffer.push_back(CDataBankTextEntry(narrator_index));
            Entries[index] = &TextEntryBuffer.back();
        }
        // Inferred: an else-if chain (retail calls the group push_back that separate ifs expand; the Shape note above).
        else if (datatype == 1) {
            GroupEntryBuffer.push_back(CDataBankGroupEntry());
            Entries[index] = &GroupEntryBuffer.back();
        }
        else if (datatype == 2) {
            CMemoryDataInputStream info_stream(info_buffer.GetAsCArray(), info_buffer.size());
            unsigned long narrator_count = info_stream.ReadULONG();
            Narrators.resize(narrator_count);
            for (unsigned long c1 = 0; c1 < narrator_count; ++c1)
                Narrators[c1] = info_stream.ReadNullTerminatedString();
        }
        CBankFile::NotifyEntryAdded(datatype, index, info_buffer);
    }
}
}