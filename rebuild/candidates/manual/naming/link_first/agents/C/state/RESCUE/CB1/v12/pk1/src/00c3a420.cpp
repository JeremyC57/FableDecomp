// PKCOneShotQueue<SInstanceStartMessage>::Put -- keep the message; a filled queue is reported
// Leaf: ?Put@?$PKCOneShotQueue@USInstanceStartMessage@@@@UAEXABUSInstanceStartMessage@@@Z
// Flags: /EHsc
// Naming (kit C_PKTABLES_1, 2026-12-25): the self was ?Push@?$PKCOneShotQueue@USInstanceStartMessage@@@@UAEXPBUSInstanceStartMessage@@@Z.
// Name (kit C_PKTABLES_1): the four other queues of CInstance's channels (tables 0x012B5484, 0x012B5494, 0x012B54A4, 0x012B54C4) have Take and Put in the slots 0 and 1;
//   one template, one pair of names. The class comes from libpk/PKCOneShotQueue.h now.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3A420, 224 bytes, thiscall `ret 4`, EH-framed (the trace string, state 0).
// Identity: slot 1 of the one-shot queue vtable 0x012B54B4 (its only reference, 0x012B54B8), next to Take 0x00C3A330;
//   the PKCOneShotQueue.h template's second function (as 0x00C1DE50 for SFileReply) over a 16-byte item whose type is unproven.
//   Retail sets no result register, so Push returns void. Catalog gapscan name is a placeholder.
// Callees: the trace string's `__fastcall` appenders 0x00C0DEC0 / 0x00C0DF00, its destructor 0x00C0BA40, the debugger
//   break temporary 0x00C16750; globals 0x0139C900 (empty buffer) and 0x0143BB2C (report hook).
class CString {
public:
    char* m_pBuffer;
    CString(char* buffer) : m_pBuffer(buffer) { }
    CString& __fastcall operator<<(const char* text); // 0x00C0DEC0
    CString& __fastcall operator<<(long value);       // 0x00C0DF00
    ~CString();                                       // 0x00C0BA40
};
struct CDebugBreak { CDebugBreak(); };                     // 0x00C16750
extern char* _afxPchNil;                                   // 0x0139C900
extern void (__fastcall* g_pfnAssertHook)(const char*);    // 0x0143BB2C
#include "libpk/PKCOneShotQueue.h"

template <class T> void PKCOneShotQueue<T>::Put(const T& value)
{
    if (Filled != 0) {
        {
            CString s(_afxPchNil);
            s << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCOneShotQueue.h" << "(" << 35 << ") : " << "Already filled this queue!" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(s.m_pBuffer);
        }
        CDebugBreak();
    }
    Value = value;
    Filled = 1;
}

template void PKCOneShotQueue<SInstanceStartMessage>::Put(const SInstanceStartMessage&);
