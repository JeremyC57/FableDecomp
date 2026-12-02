// CTCSinglePersonOccupiable::IsOfType(unsigned long) -- true when the owner's def carries the occupiable sub-def and that sub-def's type flags (+0x28) share a bit with the mask
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0087C420, length 76 bytes (+4 int3 padding).
// Callees: CDefClassBase::GetSubDef<T>(CDefPointer<const T>*) @ 0x0087C490 (bool; the manifest instantiation name
// "CAICreatureWillPowerIndicatorDef" is a folded twin), the sub-def's virtual slot 1 (+0x04, destroy when its reference
// count at +4 drops to zero). Callers: 0x006A8974, 0x006A8A1C, 0x007037B9.
// Layout: ParentThing at +4 (CTCBase); the thing's def pointer at +0x70.
// Shape: the 4-byte CDefPointer local lives in the `push ecx` slot, zeroed by its constructor after its address is
// pushed; its inline destructor (`dec [p+4] ; jne ; call [vt+4]`) is duplicated into both return paths; the def pointer
// is read into ecx once after the call (`mov ecx,[esp]`) and serves the flag test and both releases. GetSubDef has a
// same-TU out-slot-only stand-in body (the out word does not escape), and the def class is read into a local first
// (`mov eax,[ecx+4] ; mov ecx,[eax+0x70]`).
// Probe (wfr3 C26): declaration-only member template (engine/CDefClassBase.h) on engine/CDefPointer.h, COccupiableDef from
//   engine/COccupiableDef.h (FABLE_RETAIL_COCCUPIABLEDEF_VIRTUAL_MODEL, TypeFlags +0x28); no same-TU body.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_COCCUPIABLEDEF_VIRTUAL_MODEL
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/COccupiableDef.h"

class CThing { public:
    unsigned char  _pad[0x70];
    CDefClassBase* m_pDef;                   // +0x70
};

class CTCSinglePersonOccupiable { public:
    void*   m_vtable;                        // +0x00
    CThing* ParentThing;                     // +0x04 (CTCBase)
    bool IsOfType(unsigned long typeMask);
};

bool CTCSinglePersonOccupiable::IsOfType(unsigned long typeMask)
{
    CDefClassBase* defClass = ParentThing->m_pDef;
    CDefPointer<const COccupiableDef> subDef;
    if (defClass->GetSubDef(&subDef) && (subDef->TypeFlags & typeMask))
        return true;
    return false;
}