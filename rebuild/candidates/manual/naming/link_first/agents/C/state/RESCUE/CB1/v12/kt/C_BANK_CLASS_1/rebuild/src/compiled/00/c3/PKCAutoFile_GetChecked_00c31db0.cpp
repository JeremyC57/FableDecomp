// PKCAutoFile::GetChecked(): the open file; reports an empty holder first.
// Leaf: ?GetChecked@PKCAutoFile@@QAEPAVCAudioFile@@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C31DB0, 186 bytes.
// Identity: the assertion's text names .\\PKCAutoFile.cpp, line 26; LoadBankByFormat 0x00C174A0 and 0x00C172F0 call it. Descriptive.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ?GetChecked@PKCAutoFile@@QAEPAXXZ.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#include "engine/CString.h"
#include "libpk/PKCAutoFile.h"

CAudioFile* PKCAutoFile::GetChecked()
{
    if (m_pFile == 0) {
        {
            CString line;
            line << ".\\PKCAutoFile.cpp" << "(" << 26L << ") : " << "Should have checked first..." << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    return m_pFile;
}
