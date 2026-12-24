// Leaf: ?Clone@CDiskFileWin32@@UBEPAVCAFile@@XZ
// CDiskFileWin32::Clone() const -- a new CDiskFileWin32 copy-constructed from this one (the copy constructor inlined)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0099AE00, length 80 bytes.
// Callees: operator new @ 0x00BFEA1A (0x1c bytes), CBaseClassNonCopyable::CBaseClassNonCopyable() @ 0x0099A2F0, CWideString::CWideString() @ 0x0099AED0,
// CDiskFileWin32::Open @ 0x0099A6A0 with (other.Pathname, 1, 2). Vtable 0x0122D06C = CDiskFileWin32. Virtual (slot 1).
// Shape: `add esp,4` after operator new (the result is used), the placement null test, then the inline copy constructor
// (the out-of-line copy @ 0x0099ADC0 is the same body); a null allocation returns null.
#define FABLE_RETAIL_CDISKFILEWIN32_COPYCTOR
#define FABLE_RETAIL_CDISKFILEWIN32
#include "engine/CDiskFileWin32.h"

CAFile* CDiskFileWin32::Clone() const
{
    return new CDiskFileWin32(*this);
}