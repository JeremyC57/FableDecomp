// CThreadedFileManager::ProcessDirtyDiscError() -- does nothing in Fable.exe
// Leaf: ?ProcessDirtyDiscError@CThreadedFileManager@@SIXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0098E1B0, 1 byte. CMainGameComponent::Run 0x004189C2 calls it once a frame.
// Name: Ego_r.pdb and FableWin.pdb; the call stands at the same place of Run in FableWin.exe.
#define FABLE_RETAIL_CTHREADEDFILE
#define FABLE_RETAIL_CTHREADEDFILE_PROCESS_PASS27
#define FABLE_RETAIL_CTHREADEDFILEMANAGER_PROCESSDIRTYDISCERROR
#include "engine/CThreadedFileManager.h"

void __fastcall CThreadedFileManager::ProcessDirtyDiscError()
{
}
