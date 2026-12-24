// std::vector<CEngineMap*, std::allocator<CEngineMap*> >::resize(unsigned long, const T&) -- 4-byte elements: shrinking copies the (empty) tail down with memmove through the inlined helper and moves `last`, growing calls _M_fill_insert @ 0x00B43F80 at the end
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B44170, oracle length 87 bytes.
// Leaf: ?resize@?$vector@PAVCEngineMap@@V?$allocator@PAVCEngineMap@@@std@@@std@@QAEXIABQAVCEngineMap@@@Z
//
// Retail bytes:  mov edx,[n] ; push esi ; push edi ; mov edi,ecx ; mov eax,[edi+4] ; mov esi,[edi] ; mov ecx,eax ; sub ecx,esi ; sar ecx,2 ; cmp edx,ecx ; jae G ; cmp eax,eax ; lea ecx,[esi+edx*4] ; jne M ; mov eax,ecx ; mov [edi+4],eax ; pop edi ; pop esi ; ret 8 ; M: mov esi,eax ; sub esi,eax ; push esi ; push eax ; push ecx ; call memmove ; add esp,0Ch ; add eax,esi ; mov [edi+4],eax ; pop edi ; pop esi ; ret 8 ; G: mov esi,[value] ; push esi ; sub edx,ecx ; push edx ; push eax ; mov ecx,edi ; call _M_fill_insert ; pop edi ; pop esi ; ret 8
// Retail vector resize for 4-byte scalars: when the new size is smaller, `erase(begin() + n,
// end())` is inlined as the copy-down helper -- `if (last != end)` is kept although both are
// the end pointer (`cmp eax,eax`), the tail is moved with memmove (@ 0x00BFEAE6) and the new end
// is the destination plus the byte count -- followed by the store of `last`; otherwise
// _M_fill_insert @ 0x00B43F80 appends `n - size()` copies of the value at the end. The manifest label
// is propagated across element sizes; the element type is the one of the caller. One of 17 bodies of this shape.
#include "stlport/fable_containers.h"
class CEngineMap;
extern "C" void* __cdecl memmove(void* dest, const void* src, unsigned int count);

namespace std {
// Scaffolding: explicit specialisation; the members are the ones of the shared container.
template <>
class vector<CEngineMap*, std::allocator<CEngineMap*> > {
public:
    CEngineMap** first;                      // +0
    CEngineMap** last;                       // +4
    CEngineMap** end;                        // +8
    void _M_fill_insert(CEngineMap** where, unsigned int count, CEngineMap* const& value);   // 0x00B43F80
    static CEngineMap** CopyDown(CEngineMap** src, CEngineMap** srcEnd, CEngineMap** dest)
    {
        if (src == srcEnd)
            return dest;
        unsigned long bytes = (unsigned long)((char*)srcEnd - (char*)src);
        return (CEngineMap**)((char*)memmove(dest, src, bytes) + bytes);
    }
    void resize(unsigned int n, CEngineMap* const& value);
};
}

void std::vector<CEngineMap*, std::allocator<CEngineMap*> >::resize(unsigned int n, CEngineMap* const& value)
{
    if (n < (unsigned long)(last - first))
        last = CopyDown(last, last, first + n);   // erase(begin() + n, end())
    else
        _M_fill_insert(last, n - (last - first), value);
}
