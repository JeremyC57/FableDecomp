// CTBaseSingletonNoDefaultAlloc<CPlayerGui>::`scalar deleting destructor'(unsigned int) -- the template's empty inline virtual destructor,
//   this copy from one translation unit
// Leaf: ??_G?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0043CB60, oracle length 31 bytes: restores the class's vtable (0x01231720, RTTI
//   .?AV?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@), frees the object when bit 0 of the flag is set (operator delete 0x00BFE9BC) and
//   returns `this`; no ??1 call, so the destructor is inline and empty.
// Header port (NF524, 2026-11-30; R522-3): the template of engine/CTBaseSingletonNoDefaultAlloc.h under HP28's
//   FABLE_RETAIL_SINGLETON_INLINE_DTOR (the virtual destructor inline and empty). Self ??_G?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@UAEPAXI@Z
//   is in Ego_r.pdb only (one PDB, used as proven); 0x0043B570 binds the slot-0 alias ??_E of the same class at this address. Was the
//   non-template local struct (??_GCTBaseSingletonNoDefaultAlloc@@UAEPAXI@Z).
#define FABLE_RETAIL_SINGLETON_INLINE_DTOR
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
class CPlayerGui;

// VC7.1 emits a class's vtable (and the deleting destructor it references) in every translation unit that constructs the object; this
// helper is that construction, nothing more.
// LF5 (link-first, LF5_MAKEONE_1): MakeOne is file-local (anonymous namespace). It was an external ?MakeOne@@YAPAXXZ that 204 landed rows
//   defined strongly (group-1 collision, LNK2005); the object is unchanged but for that helper's name (objeq under the ?A0x rename).
namespace {
void* MakeOne()
{
    return new CTBaseSingletonNoDefaultAlloc<CPlayerGui>;
}
}
