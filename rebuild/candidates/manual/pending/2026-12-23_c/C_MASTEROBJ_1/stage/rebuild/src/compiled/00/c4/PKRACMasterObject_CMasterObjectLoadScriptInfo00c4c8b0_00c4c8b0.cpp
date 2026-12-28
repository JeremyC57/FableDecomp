// PKRACMasterObject::ReadPart(reader, block, blocks, offset, dest, size) -- start a read of whole blocks into a buffer of the slave, which copies the part that is wanted
// Leaf: ?ReadPart@PKRACMasterObject@@QAEXPAVCAudioFile@@KKKPAEK@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4C8B0, 499 bytes, `ret 18h`; built under /EHsc.
// Name: the class after its file, the text ".\PKRACMasterObject.cpp" in the messages; member names descriptive (libpk stands in no PDB).
// Callees of the message: CString::operator<< 0x00C0DEC0 and 0x00C0DF00, ~CString 0x00C0BA40, CDebugBreak 0x00C16750; the hook g_pfnAssertHook 0x0143BB2C.
// Callees: PKRASlaveObject_Local::PKRASlaveObject_Local 0x00C62C70 and GetBuffer 0x00C62C20, the reader (slots 1 and 2), AddFailure 0x00C4C330, AddSent 0x00C4C6C0.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"
#include "libpk/PKRACMasterObject.h"
#include "libpk/CAudioFile.h"
#include "libpk/PKRASlaveCallback.h"
#include "libpk/PKRASlaveObject.h"

void PKRACMasterObject::ReadPart(CAudioFile* reader, unsigned long block, unsigned long blocks, unsigned long offset, unsigned char* dest, unsigned long size)
{
    PKCProtectionInstance lock(&Section);
    if (Finalised) {
        {
            CString line;
            line << ".\\PKRACMasterObject.cpp" << "(" << 98L << ") : " << "Dependancy already finalised - this could be a dead object!" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    unsigned long blockSize = reader->GetUnitSize();
    PKRASlaveObject_Local* slave = new PKRASlaveObject_Local(this, blockSize * blocks, size, offset, dest);
    if (!slave) {
        {
            CString line;
            line << ".\\PKRACMasterObject.cpp" << "(" << 105L << ") : " << "EMEM" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    if (!reader->Read(block, blocks, (void*)(offset + size), slave->GetBuffer(), slave, &g_RASlaveCallback)) {
        delete slave;
        AddFailure();
    } else {
        AddSent();
    }
}
