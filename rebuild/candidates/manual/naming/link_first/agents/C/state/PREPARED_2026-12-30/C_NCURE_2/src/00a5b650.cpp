// CCachedFile::Copy(const CCachedFile& rhs) -- copy another cached file's state: position, open / valid flags, path name, buffer start, a shared clone of its disk file (or release ours), and its buffered bytes
// Flags: /Gr
// Leaf: ?Copy@CCachedFile@@AAEXABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5B650, 184 bytes, `ret 4`. Ego_d.pdb: one parameter `rhs`, no locals.
// Callees: CWideString::operator= 0x0099B7D0, the disk file's virtual Clone (slot 14, +0x38), CCountedPointer<CAFile>::Reset 0x0050F550,
//   operator delete 0x00BFE9BC (the inline ReleaseData), memmove 0x00BFEAE6 (DataBuffer.clear), the random-access STLport __copy
//   0x009E9900 (__fastcall, hidden result in ecx, the tag and the (int*)0 distance pushed) for std::copy into back_inserter(DataBuffer).
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCACHEDFILE_COPY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_COPY_GENERIC_INLINE
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCachedFile.h"
// The grow-and-insert 0x00485B6C is size-built (frame pointer) in retail: STLport's text with the byte fill 0x0047CE40 called directly.
// /Gr: __copy_trivial 0x00405BA0 and fill take ecx / edx there (YI), as in the home row.
// Inline-budget: __declspec(noinline) -- __copy 0x009E9900 (93 bytes) expands push_back and calls this body (0x009E993A); without it the copy
//   of __copy calls push_back (62 bytes, differs at 0xf).
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace std {
template<> inline
#ifdef _MSC_VER
__declspec(noinline)
#endif
void vector<unsigned char>::_M_insert_overflow(iterator position, const unsigned char& x, const __true_type&, size_type fillLength, bool atEnd)
{
    const size_type oldSize = size();
    const size_type len = oldSize + (max)(oldSize, fillLength);
    unsigned char* newStart = this->_M_end_of_storage.allocate(len);
    unsigned char* newFinish = (unsigned char*)__copy_trivial(this->_M_start, position, newStart);
    fill(newFinish, newFinish + fillLength, x);
    newFinish += fillLength;
    if (!atEnd)
        newFinish = (unsigned char*)__copy_trivial(position, this->_M_finish, newFinish);
    _M_clear();
    _M_set(newStart, newFinish, newStart + len);
}
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif

void CCachedFile::Copy(const CCachedFile& rhs)
{
    Position = rhs.Position;
    Opened = rhs.Opened;
    Pathname = rhs.Pathname;
    BufferStartPosition = rhs.BufferStartPosition;
    BufferValid = rhs.BufferValid;
    if (!rhs.PDiskFile.IsNull())
        PDiskFile.Reset(rhs.PDiskFile->Clone());
    else
        PDiskFile.ReleaseData();
    DataBuffer.clear();
    std::copy(rhs.DataBuffer.begin(), rhs.DataBuffer.end(), std::back_inserter(DataBuffer));
}