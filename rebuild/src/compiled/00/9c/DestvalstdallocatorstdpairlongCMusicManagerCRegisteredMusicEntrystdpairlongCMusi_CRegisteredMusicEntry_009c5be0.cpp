// CFileInstaller::CFileInfo::~CFileInfo() -- the inline destructor: DstPath +4, then SrcPath +0 (tail jump)
// Leaf: ??1CFileInfo@CFileInstaller@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C5BE0; unreferenced in retail (no call, no data).
// Identity: two CWideString members at +0 and +4 in the file installer's object; the record of 0x009C3130 and 0x009C6640. Name: both PDBs' class.
#define FABLE_RETAIL_CFILEINSTALLER_CFILEINFO_INLINE_DTOR
#include "engine/CCountedPointer.h"
#include "engine/CFileInstaller.h"
namespace {
// Fidelity: scaffolding, not retail: emits the header's implicit-inline destructor.
void DestroyLocalInput(const CFileInstaller::CFileInfo& other) { CFileInstaller::CFileInfo input(other); }
}
