// CDiskFileWin32::`scalar deleting destructor'(unsigned int flags) -- run the destructor, then free the object when bit 0 of flags is set
// Leaf: ??_GCDiskFileWin32@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004016B0, 51 bytes. Callees: CDiskFileWin32::Close 0x0099A920, ~CWideString 0x0099B510, ~CBaseClassNonCopyable 0x0099A300, operator delete 0x00BFE9BC.
// Identity: slot 0 of the class table 0x0122D06C in Fable.exe, whose type descriptor names this class; the name is in Ego_r.pdb and FableWin.pdb.
// Unit: the compiler generates this function beside the class table. The helper below runs the inline destructor of engine/CDiskFileWin32.h, which stores the table, so this unit
//   emits both. The unit of 0x009A3460, which 0x00401630 includes, is not used: it holds a copy of CAFile::CAFile() that differs from 0x00415C10.
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CDISKFILEWIN32
#include "engine/CDiskFileWin32.h"
namespace {
// Fidelity: scaffolding, not retail. Destroys one file in place, so that this unit has the class table and with it the function above. Never called.
void DestroyDiskFile(CDiskFileWin32& file)
{
    file.CDiskFileWin32::~CDiskFileWin32();
}
}
