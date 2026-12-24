// CDiskFileWin32::CDiskFileWin32(const CWideString&, FileAccessType, unsigned long) -- CBase, own vtable, empty pathname, then Open
// Leaf: ??0CDiskFileWin32@@QAE@ABVCWideString@@W4FileAccessType@@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0099AD80, length 64 bytes.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable() @ 0x0099A2F0, CWideString::CWideString() @ 0x0099AED0 on Pathname (+0x18),
// CDiskFileWin32::Open(const CWideString&, FileAccessType, unsigned long) @ 0x0099A6A0 (virtual, called directly from the
// constructor). Vtable 0x0122D06C = CDiskFileWin32. PDB CDiskFileWin32 (0x1c bytes): bool Opened +0x14, CWideString Pathname +0x18.
// Shape: the three arguments are reloaded into eax/ecx/edx and pushed right to left; `this` returns in eax.
#define FABLE_RETAIL_CDISKFILEWIN32
#include "engine/CDiskFileWin32.h"

CDiskFileWin32::CDiskFileWin32(const CWideString& pathname, FileAccessType access, unsigned long flags)
{
    Open(pathname, access, flags);
}