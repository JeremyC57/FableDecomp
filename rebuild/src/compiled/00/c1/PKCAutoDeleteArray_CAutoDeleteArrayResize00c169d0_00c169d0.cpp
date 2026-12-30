// PKCAutoDeleteArray<unsigned short>::Resize(count) -- EH-framed resize of an owned unsigned short array (the manifest's "CDefStringWide_ReserveCapacity" is propagated): unchanged for the same count; a zero count frees the block (`operator delete`) and clears both words; otherwise a new block of count elements is obtained (`operator new`, no cookie), its absence raising the "EMEM" warning (PKCAutoDeleteArray.h line 57: an MFC-style string in a nested block handed to the assert hook at 0x0143BB2C, then the empty CDebugBreak temporary @ 0x00C16750 in the dead argument slot; state 0 covers the string), the smaller of the old and new counts (`keep = count; if (Count < count) keep = Count;` -- the ternary and the Dinkumware `min` helper both schedule the compare differently) copied element by element when non-zero, the old block freed when present and the words replaced
// Leaf: ?Resize@?$PKCAutoDeleteArray@G@@QAEXK@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C169D0, oracle length 316 bytes. Built under /EHsc.
// Retail bytes:  ... mov ebx,[esp+18h] ; push esi ; mov esi,ecx ; mov eax,[esi+4] ; cmp ebx,eax ; je done ; test ebx,ebx ; jne grow ; test eax,eax ; je a ; mov eax,[esi] ; push eax ; call operator delete ; add esp,4 ; mov [esi],ebx ; a: mov dword ptr [esi+4],0 ; ... ret 4 ; grow: lea ecx,[ebx+ebx] ; push edi ; push ecx ; call operator new ; mov edi,eax ; add esp,4 ; test edi,edi ; jne copy ; mov edx,[_afxPchNil] ; mov [esp+0Ch],edx ; mov edx,offset "d:\dev\audio\ver_fable_1.5_b\libpk\PKCAutoDeleteArray.h" ; lea ecx,[esp+0Ch] ; mov [esp+18h],eax ; call operator<< ; ... mov edx,39h ; ... call operator<<(long) ; ... call operator<< ("EMEM") ; ... call operator<< ("\n") ; mov eax,[g_pfnAssertHook] ; test eax,eax ; je skip ; mov ecx,[esp+0Ch] ; call eax ; skip: lea ecx,[esp+0Ch] ; mov dword ptr [esp+18h],-1 ; call ~CString ; lea ecx,[esp+20h] ; call CDebugBreak::CDebugBreak ; copy: mov eax,[esi+4] ; cmp eax,ebx ; mov ecx,ebx ; jae b ; mov ecx,eax ; b: test ecx,ecx ; je c ; xor eax,eax ; test ecx,ecx ; jbe c ; loop: mov edx,[esi] ; mov dx,[edx+eax*2] ; mov [edi+eax*2],dx ; inc eax ; cmp eax,ecx ; jb loop ; c: mov eax,[esi] ; test eax,eax ; je d ; push eax ; call operator delete ; add esp,4 ; d: mov [esi],edi ; mov [esi+4],ebx ; pop edi ; done: ... ret 4
// The twin at 0x00C31810 resizes a `malloc`/`free` array.
void* __cdecl operator new(unsigned int size);
void __cdecl operator delete(void* block);
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"

#define FABLE_RETAIL_PKCAUTODELETEARRAY_ELEMENTS
#include "libpk/PKCAutoDeleteArray.h"

template <class T> void PKCAutoDeleteArray<T>::Resize(unsigned long count)
{
    if (count == Count)
        return;
    if (count == 0) {
        if (Count) {
            delete[] Data;
            Data = 0;
        }
        Count = 0;
        return;
    }
    T* block = new T[count];
    if (!block) {
        {
            CString line;
            line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCAutoDeleteArray.h" << "(" << 57L << ") : " << "EMEM" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    unsigned long keep = count; if (Count < count) keep = Count;
    if (keep != 0) {
        for (unsigned long i = 0; i < keep; ++i)
            block[i] = Data[i];
    }
    if (Data)
        delete[] Data;
    Data = block;
    Count = count;
}
template void PKCAutoDeleteArray<unsigned short>::Resize(unsigned long);
