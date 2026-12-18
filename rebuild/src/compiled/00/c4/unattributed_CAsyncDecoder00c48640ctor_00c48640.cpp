// Leaf: ??0CASyncDecoder@@QAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// CASyncDecoder::CAsyncDecoder() -- EH-framed default constructor (the manifest's "CScriptDefinitionManager_Initialize" is propagated): the decoder base is built first (@ 0x00C485E0; destructor @ 0x00C48220, state 0), the thread pointer at +0x38 cleared, an 8-byte thread parameter record {0x3000, 0} built on the frame and a 12-byte worker thread allocated from the decoder and the record (null-checked `new`, state 1 frees it if the constructor @ 0x00C355E0 throws); a null thread raises the "EMEM" warning (CASyncDecoder.cpp line 193; state 2 covers the string, the trace temporary lands on a free frame byte)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C48640, oracle length 254 bytes. Built under /EHsc.
// Retail bytes:  ... sub esp,14h ; push ebx ; push esi ; mov esi,ecx ; mov [esp+10h],esi ; call CDecoderBase::CDecoderBase ; xor ebx,ebx ; push 0Ch ; mov [esp+28h],ebx ; mov [esi+38h],ebx ; mov [esp+1Ch],ebx ; mov dword ptr [esp+18h],3000h ; call operator new ; add esp,4 ; mov [esp+0Ch],eax ; cmp eax,ebx ; mov byte ptr [esp+24h],1 ; je null ; lea ecx,[esp+14h] ; push ecx ; push esi ; mov ecx,eax ; call CWorkerThread::CWorkerThread ; jmp got ; null: xor eax,eax ; got: cmp eax,ebx ; mov byte ptr [esp+24h],bl ; mov [esi+38h],eax ; jne done ; mov edx,[g_pchNil] ; mov [esp+0Ch],edx ; mov edx,offset ".\CASyncDecoder.cpp" ; lea ecx,[esp+0Ch] ; mov byte ptr [esp+24h],2 ; call Append ; ... mov edx,0C1h ; ... call AppendNumber ; ... call Append ("EMEM") ; ... call Append ("\n") ; mov eax,[g_pfnLogSink] ; cmp eax,ebx ; je skip ; mov ecx,[esp+0Ch] ; call eax ; skip: lea ecx,[esp+0Ch] ; mov byte ptr [esp+24h],bl ; call ~CString ; lea ecx,[esp+0Bh] ; call CTrace::CTrace ; done: ... mov eax,esi ; ... ret
// The classes are named by address.
void* __cdecl operator new(unsigned int size);
extern char* _afxPchNil;            // 0x0139C900
typedef void (__fastcall* PFNLOGSINK_00c48640)(const char* text);
extern PFNLOGSINK_00c48640 g_pfnLogSink_0143bb2c;   // 0x0143BB2C

class CString { public:                  // MFC-style string: one word, the shared empty data for the default constructor
    char* m_pchData;
    CString() : m_pchData(_afxPchNil) { }
    ~CString();                       // 0x00C0BA40
    CString& __fastcall operator<<(const char* text);   // 0x00C0DEC0
    CString& __fastcall operator<<(long value);   // 0x00C0DF00
};

struct CDebugBreak {                   // empty temporary (a debug-break helper): lands on a free frame byte
    CDebugBreak();                         // 0x00C16750
};

struct SThreadParams_00c355e0 {            // 8 bytes: stack size and priority (the 0x00C355E0 row's record)
    long m_stackSize;
    long m_flags;
};

struct CWorkerThread_00c355e0 {            // 12 bytes (the 0x00C355E0 row's spelling, as CTimerHost 0x00C25B10)
    unsigned char _body[0xc];
    CWorkerThread_00c355e0(void* owner, const SThreadParams_00c355e0* params);   // 0x00C355E0
};

struct CDecoderBase_00c48640 {             // 0x38 bytes
    unsigned char _body[0x38];
    CDecoderBase_00c48640();               // 0x00C485E0
    ~CDecoderBase_00c48640();              // 0x00C48220
};

struct CASyncDecoder : CDecoderBase_00c48640 {
    CWorkerThread_00c355e0* m_pThread;     // +0x38
    CASyncDecoder();
};

CASyncDecoder::CASyncDecoder()
    : CDecoderBase_00c48640(), m_pThread(0)
{
    SThreadParams_00c355e0 params;
    params.m_flags = 0;                    // retail stores the flags before the stack size
    params.m_stackSize = 0x3000;
    m_pThread = new CWorkerThread_00c355e0(this, &params);
    if (m_pThread == 0) {
        {
            CString line;
            line << ".\\CASyncDecoder.cpp" << "(" << 193L << ") : " << "EMEM" << "\n";
            if (g_pfnLogSink_0143bb2c)
                g_pfnLogSink_0143bb2c(line.m_pchData);
        }
        CDebugBreak();
    }
}