// CEmitterDestroyEntryVisitor::CEmitterDestroyEntryVisitor(void*) -- root polymorphic class: vtable, first argument kept at +0x4
// Leaf: ??0CEmitterDestroyEntryVisitor@@QAE@PAX@Z
// Flags: /EHsc
// Naming (kit R1_VISITORS, 2026-12-24): the self was ??0CVtable_012b44c0@@QAE@PAX@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2BC80, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax,ecx ; mov ecx,[esp+4] ; mov dword ptr [eax],offset CEmitterDestroyEntryVisitor::`vftable' ; mov [eax+0x4],ecx ; ret 4
// One-argument constructor of a root polymorphic class (no base constructor call): installs the
// vtable (0x0X12B44C0, rtti-vtables.tsv), stores the first argument at +0x4.
// Argument types are not recoverable; `void*` models them. One of 19 bodies.
#include "libpk/CEmitterVisitors.h"

CEmitterDestroyEntryVisitor::CEmitterDestroyEntryVisitor(void* item)
    : m_pItem(static_cast<SEmitterSourceItem*>(item))
{
}
