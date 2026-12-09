// CCodeSectionManager::GetSectionDesc(unsigned long) -- returns the description registered for a section handle, or a shared empty description when the handle is unknown
// Leaf: ?GetSectionDesc@CCodeSectionManager@@AAEAAUCSectionDesc@1@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009F0240, 121 bytes of code (`ret 4`).
// Callees: the SectionDesc map's find @ 0x009F0D90 (STLport 4.6 _Rb_tree::find, non-const: iterator returned through the hidden pointer, the key by
//          reference -- the address of this function's own argument slot; bound under the spelling its landed self row defines),
//          CCharString::CCharString() @ 0x0099E4B0 (twice, the static's constructor), atexit @ 0x004012BC.
// Globals: the function-local static empty description `desc` @ 0x013CAA54 (Ego_r.pdb / FableWin.pdb symbols name it: `dynamic atexit destructor
//          for 'desc'`; the atexit destructor row 0x0122A940 binds the same spelling) and its guard word @ 0x013CAA64.
// Shape: `it == end()` compares with the map's header pointer (STLport: end() is the header node); the found path returns it->second (node +0x14).
//          The not-found path constructs the static once (guard bit 0) and then clears Loaded and Size on EVERY call before returning it.
// DEF77 (F-DEF73-2, queue line 3947): self on the two-PDB private spelling (was the public ?GetSectionDesc@CCodeSectionManager@@QAEABUCSectionDesc@@K@Z over
//   a global-scope CSectionDesc); `this`, CSectionDesc and the map on engine/CCodeSectionManager.h (opt-in _GETSECTIONDESC) and stlport/fable_map.h
//   (find declared only: FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30 + _OBJECT_FIND_DECL, the opaque out-of-line call retail makes). Was a row-local
//   pad model (CSectionMap::find, static s_empty, member Handle for the PDB Size). Bytes unchanged.
#define FABLE_RETAIL_CCODESECTIONMANAGER_GETSECTIONDESC
#define FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30
#define FABLE_RETAIL_CTHREADEDFILE_OBJECT_FIND_DECL
#include "engine/CCodeSectionManager.h"

CCodeSectionManager::CSectionDesc& CCodeSectionManager::GetSectionDesc(unsigned long handle)
{
    std::map<unsigned long, CSectionDesc>::iterator it = SectionDesc.find(handle);
    if (it == SectionDesc.end()) {
        static CSectionDesc desc;
        desc.Loaded = false;
        desc.Size = 0;
        return desc;
    }
    return it->second;
}
