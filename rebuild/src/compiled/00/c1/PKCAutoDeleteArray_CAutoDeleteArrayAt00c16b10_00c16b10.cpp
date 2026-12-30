// PKCAutoDeleteArray<unsigned short>::operator[](index) -- EH-framed checked element accessor over an owned unsigned short array (the manifest's "CDefString_GetBuffer" is propagated): an index not below the count at +4 raises the "Index <i> is out of range (<n>)" warning (PKCAutoDeleteArray.h line 77: an MFC-style string in a nested block, both numbers through the unsigned long operator<< @ 0x00C0DF10, handed to the assert hook at 0x0143BB2C, then the empty CDebugBreak temporary @ 0x00C16750 in the dead argument slot; state 0 covers the string); the address of the element is returned either way
// Leaf: ??A?$PKCAutoDeleteArray@G@@QAEAAGK@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C16B10, oracle length 241 bytes. Built under /EHsc.
// Retail bytes:  ... push ecx ; push ebx ; push esi ; mov ebx,ecx ; mov esi,[ebx+4] ; push edi ; mov edi,[esp+20h] ; cmp edi,esi ; jb done ; mov eax,[_afxPchNil] ; mov [esp+0Ch],eax ; mov edx,offset "d:\dev\audio\ver_fable_1.5_b\libpk\PKCAutoDeleteArray.h" ; lea ecx,[esp+0Ch] ; mov dword ptr [esp+18h],0 ; call operator<< ; ... "(" ... mov edx,4Dh ; ... call operator<<(long) ; ... ") : " ... "Index " ... mov edx,edi ; ... call operator<<(unsigned long) ; ... " is out of range (" ... mov edx,esi ; ... call operator<<(unsigned long) ; ... ")" ... "\n" ; mov eax,[g_pfnAssertHook] ; test eax,eax ; je skip ; mov ecx,[esp+0Ch] ; call eax ; skip: lea ecx,[esp+0Ch] ; mov dword ptr [esp+18h],-1 ; call ~CString ; lea ecx,[esp+20h] ; call CDebugBreak::CDebugBreak ; done: mov ecx,[ebx] ; lea eax,[ecx+edi*2] ; ... ret 4
// The twin at 0x00C2EBC0 indexes a 4-byte element array.
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"

#define FABLE_RETAIL_PKCAUTODELETEARRAY_ELEMENTS
#include "libpk/PKCAutoDeleteArray.h"

template <class T> T& PKCAutoDeleteArray<T>::operator[](unsigned long index)
{
    if (!(index < Count)) {
        {
            CString line;
            line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCAutoDeleteArray.h" << "(" << 77L << ") : " << "Index " << index << " is out of range (" << Count << ")" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    return Data[index];
}
template unsigned short& PKCAutoDeleteArray<unsigned short>::operator[](unsigned long);
