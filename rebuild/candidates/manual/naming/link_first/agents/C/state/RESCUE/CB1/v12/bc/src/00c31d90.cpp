// PKCAutoFile::~PKCAutoFile(): closes the file, if there is one.
// Leaf: ??1PKCAutoFile@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C31D90, 12 bytes.
// Identity: destructor of libpk's holder of an open file (constructor 0x00C31D80, GetChecked 0x00C31DB0, whose assertion names .\\PKCAutoFile.cpp); LoadBankByFormat 0x00C174A0 and 0x00C172F0 call it. The class name is the file's.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ?AddChildDynamically@CChangingStateComponent@@QAEXXZ.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#include "libpk/PKCAutoFile.h"

PKCAutoFile::~PKCAutoFile()
{
    if (m_pFile)
        m_pFile->Close();
}
