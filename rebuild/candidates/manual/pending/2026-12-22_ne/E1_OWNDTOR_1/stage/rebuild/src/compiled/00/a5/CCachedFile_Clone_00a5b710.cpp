// Leaf: ?Clone@CCachedFile@@UBEPAVCAFile@@XZ
// CCachedFile::Clone() const -- heap-copies this cached file: `new CCachedFile(*this)` with the copy
// constructor inlined (CBase(), this vtable, empty CArray, empty CWideString, null CCountedPointer, then
// CCachedFile::Copy(other)); a failed allocation returns 0.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5B710, length 79 bytes.
// Callees: operator new @ 0x00BFEA1A, CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0, CWideString::CWideString @ 0x0099AED0,
// CCachedFile::Copy @ 0x00A5B650, all from engine/CCachedFile.h. Vtable 0x012724D4 = CCachedFile (rtti-vtables.tsv).
// Layout (landed CCachedFile::CCachedFile @ 0x00A5B590): +4 Position, +8 BufferStartPosition (neither is
// touched here -- Copy fills them), +0xC DataBuffer (CArray<unsigned char>, its three words
// zeroed by the inline vector constructor), +0x18 Pathname
// (CWideString, out-of-line constructor), +0x1C PDiskFile (CCountedPointer<CAFile>, zeroed inline),
// +0x24 Opened / +0x25 BufferValid (left to Copy). The vtable store precedes the zero stores because the
// zeroed members are embedded objects with inline constructors; the copy constructor's body calls Copy.
// Return type is CAFile* (mangled name ?Clone@CCachedFile@@UBEPAVCAFile@@XZ).
#define FABLE_RETAIL_CCACHEDFILE_COPY
#define FABLE_RETAIL_CCACHEDFILE_COPY_CTOR_INLINE
#define FABLE_RETAIL_CCACHEDFILE_DTOR_DECL_ONLY           // ~CCachedFile 0x00826380 stays a call
#include "engine/CCachedFile.h"

CAFile* CCachedFile::Clone() const
{
    return new CCachedFile(*this);
}
