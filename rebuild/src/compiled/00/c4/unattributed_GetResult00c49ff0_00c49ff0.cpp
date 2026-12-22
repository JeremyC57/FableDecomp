// PKCMailbox<CCodaFrame*>::Receive() -- wait on the item semaphore, then take the oldest item from the queue (slot 0) under the mailbox lock; an empty queue is traced (PKCMailbox.h line 63).
// Leaf: ?Receive@?$PKCMailbox@PAVCCodaFrame@@@@QAEPAVCCodaFrame@@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C49FF0, oracle length 236 bytes. Built under /EHsc.
// Retail bytes:  ... lea ecx,[esi+1Ch] ; call CSemaphore::Wait ; push esi ; lea ecx,[esp+10h] ; call CScopedLock::CScopedLock ; mov ecx,[esi+18h] ; mov eax,[ecx] ; mov dword ptr [esp+1Ch],0 ; call [eax+8] ; test eax,eax ; ja pop ; mov ecx,[g_pchNil] ; mov [esp+8],ecx ; mov edx,offset file ; lea ecx,[esp+8] ; mov byte ptr [esp+1Ch],1 ; call Append ; ... AppendNumber(3Fh) ... ; mov eax,[g_pfnLogSink] ; test eax,eax ; je rel ; mov ecx,[esp+8] ; call eax ; rel: lea ecx,[esp+8] ; mov byte ptr [esp+1Ch],0 ; call ~CString ; lea ecx,[esp+7] ; call CTrace::CTrace ; pop: mov ecx,[esi+18h] ; mov edx,[ecx] ; call [edx] ; lea ecx,[esp+0Ch] ; mov esi,eax ; mov dword ptr [esp+1Ch],-1 ; call ~CScopedLock ; ... mov eax,esi ... ret
// Class: PKCMailbox<CCodaFrame*> of libpk/PKCMailbox.h, the mailbox of free frames at CCodaFrameStreamer +0x1c; descriptive (no PDB covers libpk).
// The same body for a file request is the landed 0x00C1B030.
#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#include "libpk/CCodaFrameStreamer.h"
#include "libpk/PKCProtectionInstance.h"

typedef void (__fastcall* PFNASSERTHOOK)(const char* message);
extern PFNASSERTHOOK g_pfnAssertHook;            // 0x0143BB2C
extern char* _afxPchNil;                         // 0x0139C900
class CString {                                  // libpk's string: one word
public:
    char* m_pchData;
    CString() : m_pchData(_afxPchNil) { }
    ~CString();                                  // 0x00C0BA40
    CString& __fastcall operator<<(const char* text);   // 0x00C0DEC0
    CString& __fastcall operator<<(long value);  // 0x00C0DF00
};
struct CDebugBreak { CDebugBreak(); };           // 0x00C16750

template<class T> T PKCMailbox<T>::Receive()
{
    m_available.Wait();
    PKCProtectionInstance lock(&m_lock);
    if (!(m_pQueue->GetCount() > 0)) {
        {
            CString line;
            line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCMailbox.h" << "(" << 63L << ") : " << "the queue is out of step with the mailbox handler" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    return m_pQueue->Pop();
}

template CCodaFrame* PKCMailbox<CCodaFrame*>::Receive();
