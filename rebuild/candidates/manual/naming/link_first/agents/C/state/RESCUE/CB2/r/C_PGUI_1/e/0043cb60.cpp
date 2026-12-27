// CTBaseSingletonNoDefaultAlloc<CPlayerGui>::`scalar deleting destructor'(unsigned int) -- the template's empty inline virtual destructor,
//   this copy from one translation unit
// Leaf: ??_G?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0043CB60, oracle length 31 bytes: restores the class's vtable (0x01231720, RTTI
//   .?AV?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@), frees the object when bit 0 of the flag is set (operator delete 0x00BFE9BC) and
//   returns `this`; no ??1 call, so the destructor is inline and empty.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Fable.exe's class table of CPlayerGui's base has it in slot 0.
// Template: engine/CTBaseSingletonNoDefaultAlloc.h with the virtual destructor inline and empty and the constructor protected, as in Ego_r.pdb and FableWin.pdb.
//   The explicit instantiation writes the class table and this function; Fable.exe has them from player_gui.obj, whose constructor 0x0043B570 is a row of its own.
#define FABLE_RETAIL_SINGLETON_INLINE_DTOR
#define FABLE_RETAIL_SINGLETON_PROTECTED_CTOR
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
class CPlayerGui;
template class CTBaseSingletonNoDefaultAlloc<CPlayerGui>;
