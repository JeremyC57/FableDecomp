// PKCTRRedblackTree::~PKCTRRedblackTree() -- EH-framed destructor (vtable 0x012B2F0C over the base 0x012B2DB0): when the head pointer at +0x20 does not point at the sentinel at +0xc the list is not empty and `.\\PKCTRRedblackTree.cpp(79) : Error: There are still items in this map` is logged through a stack string (in its own block, state 1 over the base state 0; chained `__fastcall` builders, optional sink @ 0x0143BB2C, release @ 0x00C0BA40) with an empty trace temporary on a dead frame byte (@ 0x00C16750); the block at +8 is freed (`operator delete`) and nulled; the inlined base destructor stores its vtable
// Leaf: ??1PKCTRRedblackTree@@UAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C19250, oracle length 227 bytes. Built under /EHsc.
// Retail bytes:  ... mov dword ptr [esi],012B2F0Ch ; mov ecx,[esi+20h] ; lea eax,[esi+0Ch] ; cmp ecx,eax ; mov dword ptr [esp+18h],0 ; je free ; mov ecx,[g_pchNil] ; mov [esp+8],ecx ; mov edx,offset file ; lea ecx,[esp+8] ; mov byte ptr [esp+18h],1 ; call Append ; ... AppendNumber(4Fh) ... ; mov eax,[g_pfnLogSink] ; test eax,eax ; je rel ; mov ecx,[esp+8] ; call eax ; rel: lea ecx,[esp+8] ; mov byte ptr [esp+18h],0 ; call ~CString ; lea ecx,[esp+7] ; call CTrace::CTrace ; free: mov eax,[esi+8] ; test eax,eax ; je done ; push eax ; call operator delete ; add esp,4 ; mov dword ptr [esi+8],0 ; done: mov ecx,[esp+10h] ; mov dword ptr [esi],012B2DB0h ; ...
// Port (NFB16 pkctr, 2026-12-08): the self is PKCTRRedblackTree::~PKCTRRedblackTree() on libpk/PKCTRRedblackTree.h (was the made-up
//   CListNode_00c19250 over CListBase_00c19250). No PDB set names the class; the name rests on the file string `.\\PKCTRRedblackTree.cpp`
//   (this function's own log line) and the header's vtable 0x012B2F0C (15 slots, evidence/VTABLE.tsv); descriptive_names line.
//   The 0x28-byte tree every 0x012B1AB0-family container embeds; its destructor is called from all of them (evidence/CENSUS.tsv).
//   FABLE_RETAIL_LIBPK_CONTAINER_ABSTRACT: the interface destructor is inline (stores 0x012B2DB0), as at retail ??_G 0x00C17AF0, and its table has _purecall in slots 0 to 13.
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_CONTAINER_ABSTRACT
#include "libpk/PKCTRRedblackTree.h"
// The log line is built on the shared engine/CString.h (inline default constructor `m_pchData = _afxPchNil`, the `__fastcall`
//   appenders) and sent through its g_pfnAssertHook 0x0143BB2C (was the local CString / g_pfnLogSink_0143bb2c stand-ins).
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"

void __cdecl operator delete(void* block);

PKCTRRedblackTree::~PKCTRRedblackTree()
{
    if (Root != &Sentinel) {
        {
            CString line;
            line << ".\\PKCTRRedblackTree.cpp" << "(" << 79L << ") : " << "Error: There are still items in this map" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    if (POwnedAllocator) {
        operator delete(POwnedAllocator);
        POwnedAllocator = 0;
    }
}
