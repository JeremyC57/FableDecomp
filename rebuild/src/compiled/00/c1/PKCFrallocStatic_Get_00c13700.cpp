// PKCFrallocStatic::Get(unsigned long index) -- EH-framed bounds-checked element access of the libpk static pool, here PKCFrallocStatic<CCodaPlayback> (0x2c-byte elements): an index at or past the count at +4 logs `PKCFrallocStatic.h(31) : Error: Fralloc overflow` through the library's warning block and breaks; the element of the block at +0x10 is returned regardless
// Leaf: ?Get@?$PKCFrallocStatic@UCCodaPlayback@@@@QAEPAUCCodaPlayback@@K@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C13700, oracle length 202 bytes. Built under /EHsc.
// Retail bytes:  ... mov esi,ecx ; mov eax,[esi+4] ; push edi ; mov edi,[esp+1Ch] ; cmp edi,eax ; jb ok ; mov eax,[_afxPchNil] ; mov [esp+8],eax ; mov edx,offset "d:\dev\audio\ver_fable_1.5_b\libpk\PKCFrallocStatic.h" ; lea ecx,[esp+8] ; mov dword ptr [esp+14h],0 ; call operator<< ; ... operator<<(1Fh) ... ; mov eax,[g_pfnAssertHook] ; test eax,eax ; je skip ; mov ecx,[esp+8] ; call eax ; skip: lea ecx,[esp+8] ; mov dword ptr [esp+14h],-1 ; call ~CString ; lea ecx,[esp+1Ch] ; call CDebugBreak::CDebugBreak ; ok: mov ecx,[esi+10h] ; mov eax,edi ; imul eax,eax,2Ch ; add eax,ecx ; ... ret 4
// Identity (sweep1, 2026-10-25): the class is the header the warning names (libpk PKCFrallocStatic.h line 31), a
//   template: 0x00C13620 is the same accessor over the CSoundEventManager's 0xb4-byte CSoundEvents. This instantiation
//   is the manager's playback pool at +0x224 (count +0x228; TracePlaybacks 0x00C127C0 walks it, call 0x00C1280A); the
//   other call sites are 0x00C11F95, 0x00C1201A and 0x00C1C517. The 0x2c-byte element is CCodaPlayback
//   (the pool's constructor 0x00C23E00 builds it with 0x00C27AF0); it was a second model, CPlaybackSlot. No PDB covers libpk.
// Callees: CString::operator<<(const char*) 0x00C0DEC0 / operator<<(long) 0x00C0DF00 (`__fastcall`), ~CString 0x00C0BA40,
//   the optional assert hook @ 0x0143BB2C, CDebugBreak 0x00C16750 (an empty temporary homed in the dead argument slot).
// Label correction: the landed row named it CFrallocStatic_00c13700::GetSlot over CSlot_00c13700 with an address-named
//   string class; the catalog's "TextureIndex_GetByProperties" is propagated.
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_LISTENER_POOL_BODY_PASS23
#include "libpk/CCodaPlayback.h"
#include "libpk/PKCFrallocStatic.h"

template CCodaPlayback* PKCFrallocStatic<CCodaPlayback>::Get(unsigned long);
