// InstallationComplete() -- true when there is no file installer, or when it has finished copying
// Leaf: ?InstallationComplete@@YI_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042E3CE, 32 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTBaseSingleton<CFileInstaller>::Get 0x00404440, CFileInstaller::IsComplete 0x009C32B0; IsAllocated is expanded (0x013CA818).
// Form: one `||` expression in size mode; VC7.1 then builds the bool in the whole register, as Fable.exe has it.
#define FABLE_RETAIL_CTBASESINGLETON_ISALLOCATED
#define FABLE_RETAIL_CTBASESINGLETON_GET_DECL
#define FABLE_RETAIL_CFILEINSTALLER
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CFileInstaller.h"
#include "engine/CTBaseSingleton.h"
#pragma optimize("s", on)
bool FABLE_FASTCALL InstallationComplete()
{
    return !CTBaseSingleton<CFileInstaller>::IsAllocated() || CTBaseSingleton<CFileInstaller>::Get().IsComplete();
}
