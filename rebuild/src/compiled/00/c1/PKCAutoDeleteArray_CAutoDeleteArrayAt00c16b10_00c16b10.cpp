// Leaf: ?At@CAutoDeleteArray_00c16b10@@QAEPAGK@Z
// Flags: /O2 /Oy /W3 /EHsc
// CAutoDeleteArray_00c16b10::At(index) -- EH-framed checked element accessor over an owned unsigned short array (the manifest's "CDefString_GetBuffer" is propagated): an index not below the count at +4 raises the "Index <i> is out of range (<n>)" warning (PKCAutoDeleteArray.h line 77: an MFC-style string in a nested block, both numbers through the unsigned AppendNumber @ 0x00C0DF10, handed to the log sink at 0x0143BB2C, then the empty trace temporary @ 0x00C16750 in the dead argument slot; state 0 covers the string); the address of the element is returned either way
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C16B10, oracle length 241 bytes. Built under /EHsc.
// Retail bytes:  ... push ecx ; push ebx ; push esi ; mov ebx,ecx ; mov esi,[ebx+4] ; push edi ; mov edi,[esp+20h] ; cmp edi,esi ; jb done ; mov eax,[g_pchNil] ; mov [esp+0Ch],eax ; mov edx,offset "d:\dev\audio\ver_fable_1.5_b\libpk\PKCAutoDeleteArray.h" ; lea ecx,[esp+0Ch] ; mov dword ptr [esp+18h],0 ; call Append ; ... "(" ... mov edx,4Dh ; ... call AppendNumber ; ... ") : " ... "Index " ... mov edx,edi ; ... call AppendNumber(unsigned) ; ... " is out of range (" ... mov edx,esi ; ... call AppendNumber(unsigned) ; ... ")" ... "\n" ; mov eax,[g_pfnAssertHook] ; test eax,eax ; je skip ; mov ecx,[esp+0Ch] ; call eax ; skip: lea ecx,[esp+0Ch] ; mov dword ptr [esp+18h],-1 ; call ~CString ; lea ecx,[esp+20h] ; call CTrace::CTrace ; done: mov ecx,[ebx] ; lea eax,[ecx+edi*2] ; ... ret 4
// The twin at 0x00C2EBC0 indexes a 4-byte element array. The classes are named by address.
extern char* _afxPchNil;            // 0x0139C900
typedef void (__fastcall* PFNLOGSINK_00c16b10)(const char* text);
extern PFNLOGSINK_00c16b10 g_pfnAssertHook;   // 0x0143BB2C

class CString { public:                  // MFC-style string: one word, the shared empty data for the default constructor
    char* m_pchData;
    CString() : m_pchData(_afxPchNil) { }
    ~CString();                       // 0x00C0BA40
    CString& __fastcall operator<<(const char* text);   // 0x00C0DEC0
    CString& __fastcall operator<<(long value);   // 0x00C0DF00
    CString& __fastcall operator<<(unsigned long value);   // 0x00C0DF10
};

struct CDebugBreak {                   // empty temporary (a debug-break helper): lands on a dead frame byte (here the argument slot)
    CDebugBreak();                         // 0x00C16750
};

struct CAutoDeleteArray_00c16b10 {
    unsigned short* m_pData;               // +0
    unsigned long m_count;                 // +4
    unsigned short* At(unsigned long index);
};

unsigned short* CAutoDeleteArray_00c16b10::At(unsigned long index)
{
    if (!(index < m_count)) {
        {
            CString line;
            line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCAutoDeleteArray.h" << "(" << 77L << ") : " << "Index " << index << " is out of range (" << m_count << ")" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    return &m_pData[index];
}
