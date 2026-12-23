// PKRASlaveCallback::ReplyToUser(bool success, void* message) -- the read callback of the libpk RA slave objects: `message` is the slave the read was started for; hand it the result, reporting a null slave
// Leaf: ?ReplyToUser@PKRASlaveCallback@@UAEX_NPAX@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C62E60, 195 bytes (thiscall, `ret 8`; `this` unused): slot 0 and only slot of the vtable
//   0x012B93DC. The two words before it, 0x012B93D4 / 0x012B93D8, are the whole table of PKRASlaveObject (deleting destructor
//   0x00C62F30, OnComplete 0x00C62E40); the constructor 0x00C62F50 stores 0x012B93DC alone.
// Callees: the libpk message stream (`__fastcall operator<<` text 0x00C0DEC0 / number 0x00C0DF00, destructor 0x00C0BA40),
//   the report hook 0x0143BB2C, CDebugBreak 0x00C16750, then the slave's vtable slot 1 (+4) with (success, 0).
// Data: this unit defines the one object of the class, 0x0139CA38 (.data, the word 0x012B93DC). The master object passes its address
//   as the last argument (IUserCallback*) of the reader's block read, behind the slave (0x00C4C8B0, 0x00C4CAB0).
// Identity: file string ".\PKRASlaveObject.cpp", message "Null slave object" at line 0x1c (28). No PDB covers libpk: the class and object
//   names are descriptive; ReplyToUser is the slot's name in the landed interface IUserCallback (0x00C32060, vtable 0x012B32CC).
// Shape: chunk 436's PK_REPORT_ERROR macro (stream in the push-ecx slot, the CDebugBreak temporary homed in the dead
//   `message` argument slot); execution continues into the virtual call after the report.
#include "libpk/PKRASlaveCallback.h"
#include "libpk/PKRASlaveObject.h"

class CString { public:                        // 4 bytes: the message text (the library CString over the shared nil buffer)
    char* m_pBuffer;
    CString(char* buffer) : m_pBuffer(buffer) { }
    CString& __fastcall operator<<(const char* text);   // 0x00C0DEC0
    CString& __fastcall operator<<(long value);         // 0x00C0DF00
    ~CString();                        // 0x00C0BA40
};

struct CDebugBreak {                        // empty class whose constructor breaks into the debugger
    CDebugBreak();                          // 0x00C16750
};

extern char* _afxPchNil;                // 0x0139C900 (the nil string's buffer)
extern void (__fastcall* g_pfnErrorReport)(const char* text);   // 0x0143BB2C

// libpk's error report: "<file>(<line>) : <text>\n" to the installed report hook, then a debugger break.
#define PK_REPORT_ERROR(line, text)                                                         \
    {                                                                                       \
        {                                                                                   \
            CString s(_afxPchNil);                                                 \
            s << ".\\PKRASlaveObject.cpp" << "(" << (long)(line) << ") : " << text << "\n"; \
            if (g_pfnErrorReport)                                                           \
                g_pfnErrorReport(s.m_pBuffer);                                              \
        }                                                                                   \
        CDebugBreak();                                                                      \
    }

PKRASlaveCallback g_RASlaveCallback;        // 0x0139CA38

void PKRASlaveCallback::ReplyToUser(bool success, void* message)
{
    PKRASlaveObject* slave = (PKRASlaveObject*)message;
    if (!slave)
        PK_REPORT_ERROR(0x1c, "Null slave object");
    slave->OnComplete(success, 0);
}
