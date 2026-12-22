// CCodaFrameStreamer::~CCodaFrameStreamer() -- stop, release and destroy the CODA source under the sound lock, then take back and delete every frame.
// Leaf: ??1CCodaFrameStreamer@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C49650, oracle length 385 bytes. Built under /EHsc.
// Retail bytes:  ... sub esp,10h ; push ebp ; push esi ; mov esi,ecx ; push edi ; mov [esp+18h],esi ; mov dword ptr [esi],12B8138h ; push offset g_playbackSection ; lea ecx,[esp+14h] ; mov dword ptr [esp+28h],3 ; call CProfileLock::CProfileLock ; mov eax,[esi+4] ; push eax ; call IsPlaying ; test eax,eax ; je a ; mov ecx,[esi+4] ; push 0 ; push 0 ; push ecx ; call Stop ; a: mov edx,[esi+4] ; push edx ; call Release ; mov eax,[esi+4] ; push eax ; call Destroy ; xor ebp,ebp ; lea ecx,[esp+10h] ; mov [esi+4],ebp ; call ~CProfileLock ; cmp [esi+3Ch],ebp ; jbe tail ; loop: lea ecx,[esi+1Ch] ; call CFrameQueue::Pop ; mov edi,eax ; test edi,edi ; jne del ; mov ecx,[g_pchNil] ; mov [esp+10h],ecx ; mov edx,offset ".\CCodaFrameStreamer.cpp" ; lea ecx,[esp+10h] ; mov byte ptr [esp+24h],4 ; call Append ; ... mov edx,54h ; ... call AppendNumber ; ... call Append ("Null frame") ; ... call Append ("\n") ; mov eax,[g_pfnLogSink] ; test eax,eax ; je skip ; mov ecx,[esp+10h] ; call eax ; skip: lea ecx,[esp+10h] ; mov byte ptr [esp+24h],3 ; call ~CString ; lea ecx,[esp+0Fh] ; call CTrace::CTrace ; jmp next ; del: mov ecx,edi ; call CFrame::~CFrame ; push edi ; call operator delete ; add esp,4 ; next: mov eax,[esi+3Ch] ; inc ebp ; cmp ebp,eax ; jb loop ; tail: lea ecx,[esi+48h] ; mov byte ptr [esp+24h],2 ; call CPart48::~CPart48 ; lea edi,[esi+1Ch] ; mov [esp+10h],edi ; lea ecx,[edi+1Ch] ; mov byte ptr [esp+24h],5 ; call CEvent::~CEvent ; mov ecx,edi ; mov byte ptr [esp+24h],1 ; call CHandleTable::~CHandleTable ; lea ecx,[esi+8] ; mov byte ptr [esp+24h],0 ; call CPart8::~CPart8 ; mov ecx,[esp+1Ch] ; pop edi ; mov dword ptr [esi],12B80ACh ; ... ret
// Class: CCodaFrameStreamer of libpk/CCodaFrameStreamer.h, table 0x012B8138; its trace strings name .\CCodaFrameStreamer.cpp. Member names are descriptive.
// The mailbox's own destructor is expanded in place, as retail does.
#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#define FABLE_RETAIL_CCODAFRAMESTREAMER_ONFRAMEDONE
#define FABLE_RETAIL_CCODAFRAMESTREAMER_DESTRUCTOR
#include "libpk/CCodaFrameStreamer.h"
#include "libpk/PKCProtectionInstance.h"
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"

void __cdecl operator delete(void* block);
extern PKCCriticalSection g_soundLock;                                      // 0x0143BAFC
extern "C" long __stdcall CODA_IsSourcePlaying(void* source);               // 0x00C35CA0 (non-throwing)
extern "C" void __stdcall StopSource_00c49650(void* source, long a, long b);   // 0x00C35C30
extern "C" void __stdcall ReleaseSource_00c49650(void* source);             // 0x00C35D50
extern "C" void __stdcall DestroySource_00c49650(void* source);             // 0x00C35980

CCodaFrameStreamer::~CCodaFrameStreamer()
{
    {
        PKCProtectionInstance lock(&g_soundLock);
        if (CODA_IsSourcePlaying(m_pSource))
            StopSource_00c49650(m_pSource, 0, 0);
        ReleaseSource_00c49650(m_pSource);
        DestroySource_00c49650(m_pSource);
        m_pSource = 0;
    }
    for (unsigned long i = 0; i < m_frames; ++i) {
        CCodaFrame* frame = m_freeFrames.Receive();
        if (!frame) {
            {
                CString line;
                line << ".\\CCodaFrameStreamer.cpp" << "(" << 84L << ") : " << "Null frame" << "\n";
                if (g_pfnAssertHook)
                    g_pfnAssertHook(line.m_pchData);
            }
            CDebugBreak();
        } else {
            delete frame;
        }
    }
}
