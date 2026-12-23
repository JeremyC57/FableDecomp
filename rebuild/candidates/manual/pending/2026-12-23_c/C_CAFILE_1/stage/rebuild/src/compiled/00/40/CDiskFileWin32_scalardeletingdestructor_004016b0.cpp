// Leaf: ?CDiskFileWin32_scalar_deleting_destructor@@YIPAXPAVCDiskFileWin32@@HI@Z
// CDiskFileWin32::`scalar deleting destructor'(unsigned int flags) -- run the destructor, then free the object when bit 0 of flags is set
// Retail: Fable.exe (TLC, VC7.1) @ 0x004016B0, 51 bytes, slot 0 of the class table 0x0122D06C. Callees: CDiskFileWin32::Close 0x0099A920, ~CWideString 0x0099B510,
//   ~CBaseClassNonCopyable 0x0099A300, operator delete 0x00BFE9BC.
// Shape: the inline ~CDiskFileWin32 of engine/CDiskFileWin32.h is expanded here: store the class table, Close(), destroy Pathname (+0x18), run the base destructor
//   (~CAFile is implicit and expanded; its own function is 0x00401620). `flags` is tested after it. `edx` is the unused second register of __fastcall, so `flags` stands on the stack.
// Name: retail's is ??_GCDiskFileWin32@@UAEPAXI@Z; the row keeps its name until every copy of that function in the landed objects is equal.
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CDISKFILEWIN32
#include "engine/CDiskFileWin32.h"
void operator delete(void*);

void* __fastcall CDiskFileWin32_scalar_deleting_destructor(CDiskFileWin32* win32, int edx, unsigned int flags)
{
    (void)edx;
    win32->CDiskFileWin32::~CDiskFileWin32();
    // Bit 0: the caller used `delete`, so release the storage as well.
    if (flags & 1) {
        operator delete(win32);
    }
    return win32;
}
