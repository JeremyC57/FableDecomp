// Leaf: ?IsKeyEqual@CAmbientChannelList@@UBEHPBX0@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail 0x00C47B90. Unkeyed list slot 2 at 012b7fd0 logs PKCTRList.h line 39 at 012b1cdc, breaks and returns zero. 00c47340 creates this list at source +0x38. 00c470e0 adds CAmbientChannel records here.
#include "libpk/PKCTRList.h"
class CAmbientChannel;

class CAmbientChannelList : public PKCTRList<CAmbientChannel> {
public:
    virtual int IsKeyEqual(const void* key, const void* item) const;
    virtual int IsKeyLess(const void* key, const void* item) const;
    virtual void TransferAllFrom(PKCTRList<CAmbientChannel>* source);
};

class CString { public:                      // 4 bytes: the message buffer
    char* m_pBuffer;
    CString(char* buffer) : m_pBuffer(buffer) { }
    CString& __fastcall operator<<(const char* text);   // 0x00C0DEC0
    CString& __fastcall operator<<(long value);         // 0x00C0DF00
    ~CString();                       // 0x00C0BA40
};

struct CDebugBreak {                       // empty class whose constructor breaks into the debugger
    CDebugBreak();                         // 0x00C16750
};

extern char* _afxPchNil;               // 0x0139C900
extern void (__fastcall* g_pfnErrorReport)(const char* text);   // 0x0143BB2C

int CAmbientChannelList::IsKeyEqual(const void*, const void*) const
{
    {
        CString s(_afxPchNil);
        s << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCTRList.h" << "(" << 39 << ") : " << "Error: Cannot resolve access to a key object in a list!" << "\n";
        if (g_pfnErrorReport)
            g_pfnErrorReport(s.m_pBuffer);
    }
    CDebugBreak();
    return 0;
}
