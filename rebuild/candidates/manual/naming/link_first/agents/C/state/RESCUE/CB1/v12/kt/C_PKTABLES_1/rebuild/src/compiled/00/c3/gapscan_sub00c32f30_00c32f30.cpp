// CDefaultAudioFile::GetUnitSize: slot 2 of table 0x012B4F4C, asks the file manager. Descriptive.
// Leaf: ?GetUnitSize@CDefaultAudioFile@@UAEKXZ
// Naming (R1, 2026-12-24): the self was ?ForwardToMember_00c32f30@T@@QAEXXZ.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C32F30.
#include "libpk/CDefaultAudioFile.h"
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_FILE_METHODS
#include "libpk/PKCDefaultFileManager.h"

unsigned long CDefaultAudioFile::GetUnitSize()
{
    return m_pManager->GetUnitSize();
}
