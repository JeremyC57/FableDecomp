// CCodaPlayback::GetStatus() -- EH-framed, under the sound lock: "CODA reports source IS playing(position/length)" while the CODA source plays, "CODA reports source is NOT playing" otherwise; the string is returned by value
// Leaf: ?GetStatus@CCodaPlayback@@QAE?AVCString@@XZ
// Flags: /EHsc
// Identity: the element of the playback pool (0x2C bytes, class table 0x012B4034) that CSoundEventManager::TracePlaybacks 0x00C127C0 prints; it reads the source at +0x0C and the length at +0x20 of libpk/CCodaPlayback.h.
// Name: descriptive (libpk has no PDB and no RTTI); GetStatus is the name the landed caller uses. It was landed as CPlayback_00c27760::LogStatus.
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C27760, oracle length 298 bytes. Built under /EHsc.
// Retail bytes:  ... sub esp,10h ; push ebx ; push esi ; mov esi,ecx ; push offset g_playbackSection ; lea ecx,[esp+14h] ; mov dword ptr [esp+10h],0 ; call CProfileLock::CProfileLock ; mov eax,[esi+0Ch] ; mov ebx,1 ; push eax ; mov [esp+24h],ebx ; call IsPlaying ; test eax,eax ; je idle ; mov ecx,[g_pchNil] ; push edi ; mov [esp+0Ch],ecx ; push offset "CODA reports source IS playing" ; lea ecx,[esp+10h] ; mov byte ptr [esp+28h],2 ; call CString::Assign ; mov edx,[esi+0Ch] ; push edx ; call GetPosition ; mov edx,offset "(" ; lea ecx,[esp+0Ch] ; mov edi,eax ; call Append ; mov edx,edi ; mov ecx,eax ; call AppendNumber(unsigned) ; mov edx,offset "/" ; mov ecx,eax ; call Append ; mov edx,[esi+20h] ; mov ecx,eax ; call AppendNumber(unsigned) ; mov edx,offset ")" ; mov ecx,eax ; call Append ; mov esi,[esp+2Ch] ; lea eax,[esp+0Ch] ; push eax ; mov ecx,esi ; call CString::CString(const CString&) ; lea ecx,[esp+0Ch] ; mov [esp+10h],ebx ; mov byte ptr [esp+24h],bl ; call ~CString ; lea ecx,[esp+14h] ; mov byte ptr [esp+24h],0 ; call ~CProfileLock ; pop edi ; mov eax,esi ; ... ret 4 ; idle: mov esi,[esp+28h] ; push offset "CODA reports source is NOT playing" ; mov ecx,esi ; call CString::CString(const char*) ; lea ecx,[esp+10h] ; mov [esp+0Ch],ebx ; mov byte ptr [esp+20h],0 ; call ~CProfileLock ; ... mov eax,esi ; ... ret 4
#define FABLE_RETAIL_CCODAPLAYBACK_GETSTATUS
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CCodaPlayback.h"
extern PKCCriticalSection g_soundLock;   // 0x0143BAFC
extern char* _afxPchNil;            // 0x0139C900
extern "C" long __stdcall CODA_IsSourcePlaying(void* source);             // 0x00C35CA0: +0x10 flags & 0x217
extern "C" unsigned long __stdcall CODA_GetSourcePosition(void* source);   // 0x00C35CC0

class CString { public:                  // MFC-style string: one word, the shared empty data for the default constructor
    char* m_pchData;
    CString() : m_pchData(_afxPchNil) { }
    CString(const char* text);    // 0x00C0BFE0
    CString(const CString& other);   // 0x00C0DAB0
    ~CString();                       // 0x00C0BA40
    const CString& operator=(const char* text);   // 0x00C0C200
    CString& __fastcall operator<<(const char* text);   // 0x00C0DEC0
    CString& __fastcall operator<<(unsigned long value);   // 0x00C0DF10
};

CString CCodaPlayback::GetStatus()
{
    PKCProtectionInstance lock(&g_soundLock);
    if (CODA_IsSourcePlaying(m_pSource)) {
        CString line;
        line = "CODA reports source IS playing";
        unsigned long position = CODA_GetSourcePosition(m_pSource);
        line << "(" << position << "/" << m_length << ")";
        return line;
    }
    return CString("CODA reports source is NOT playing");
}