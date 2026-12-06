// CThing::ValidateThing(CCharString&) const -- ask every live thing component to validate itself (CTCBase::Validate, vftable slot 17,
// +0x44); false as soon as one refuses, true otherwise. Components marked ToBeRemoved (byte +0x08) are skipped.
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C7470, 63 bytes. CThing vftable 0x01239ABC slot 18.
// Name: Ego_r.pdb + FableWin.pdb ?ValidateThing@CThing@@UBE_NAAVCCharString@@@Z (public const virtual), declared by the shared
// engine/CThing.h FABLE_RETAIL_CTHING_ORIGINAL_VTABLE model; the component virtual is engine/CTCBase.h's
// ?Validate@CTCBase@@UBE_NAAVCCharString@@@Z (slot 17) and the inline ?IsToBeRemoved@CTCBase@@QBE_NXZ (FABLE_RETAIL_CTCBASE_SERIALISE).
// Agent BEH14 port: the row-local CThing / CTCBase / pair models (and the QAE `long` stand-in spelling) are gone.
// Shape: Components (CVectorMap<ETCInterfaceType, CTCBase*>) begin +0x44 / end +0x48; the end pointer is re-read after every call.
// Leaf: ?ValidateThing@CThing@@UBE_NAAVCCharString@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_SERIALISE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#include "fable_string.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"

bool CThing::ValidateThing(CCharString& message) const
{
    for (CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> >::const_iterator it = Components.begin();
         it != Components.end(); ++it) {
        const CTCBase* tc = it->second;
        if (!tc->IsToBeRemoved() && !tc->Validate(message))
            return false;
    }
    return true;
}
