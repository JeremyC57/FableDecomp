// CTBaseSingletonNoDefaultAlloc<CDriveManager>::`scalar deleting destructor'(unsigned int) -- the template's empty inline virtual destructor,
//   this copy from one translation unit
// Leaf: ??_G?$CTBaseSingletonNoDefaultAlloc@VCDriveManager@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009A6B70, oracle length 31 bytes: restores the class's vtable (0x0129AFEC, RTTI
//   .?AV?$CTBaseSingletonNoDefaultAlloc@VCDriveManager@@@@), frees the object when bit 0 of the flag is set (operator delete 0x00BFE9BC) and
//   returns `this`; no ??1 call, so the destructor is inline and empty.
// Header port (NF527, 2026-11-30; R525-2, the CDriveManager twin of the landed 0x0043CB60): the template of engine/CTBaseSingletonNoDefaultAlloc.h
//   under FABLE_RETAIL_SINGLETON_INLINE_DTOR (the virtual destructor inline and empty). Self ??_G?$CTBaseSingletonNoDefaultAlloc@VCDriveManager@@@@UAEPAXI@Z
//   is in Ego_r.pdb and FableWin.pdb. Was the non-template local struct (??_GCTBaseSingletonNoDefaultAlloc@@UAEPAXI@Z); its ??_7 now
//   spells the template vftable ??_7?$CTBaseSingletonNoDefaultAlloc@VCDriveManager@@@@6B@ (0x0129AFEC).
#define FABLE_RETAIL_SINGLETON_INLINE_DTOR
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
class CDriveManager;

// VC7.1 emits a class's vtable (and the deleting destructor it references) in every translation unit that constructs the object; this
// helper is that construction, nothing more.
// LF5 (link-first, LF5_MAKEONE_1): MakeOne is file-local (anonymous namespace). It was an external ?MakeOne@@YAPAXXZ that 204 landed rows
//   defined strongly (group-1 collision, LNK2005); the object is unchanged but for that helper's name (objeq under the ?A0x rename).
namespace {
void* MakeOne()
{
    return new CTBaseSingletonNoDefaultAlloc<CDriveManager>;
}
}
