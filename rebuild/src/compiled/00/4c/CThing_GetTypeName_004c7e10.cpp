// CThing::GetTypeName() const -- the registered type name of this thing's class type, from the current thing manager's
// class-type table (CClassFactory::ClassTypeInfo[Type].Name).
// Leaf: ?GetTypeName@CThing@@QBEABVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C7E10. Ego_r.pdb / FableWin.pdb ?GetTypeName@CThing@@QBEABVCCharString@@XZ.
// Shape: CClass::Type (+0x10, unsigned char) indexes the 0x14-byte CClassTypeInfo entries at CClassFactory +4; the result
//        is the address of the entry's Name (+0x10). The manager comes from the private static CThing::PCurrentThingManager
//        (0x013B8A1C) through the inline GetPCurrentThingManager.
// Naming (PLAN7 Q2 class:CThing): was the free stand-in ?CThing_GetTypeName@@YIPADPAVCThing@@@Z on a local model; now the PDB
//   member on engine/CThing.h, CThingManager.h and CClassFactory.h (FABLE_RETAIL_CCLASSFACTORY_TYPEACCESSORS).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CCLASSFACTORY_TYPEACCESSORS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHINGMANAGER
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingManager.h"

const CCharString& CThing::GetTypeName() const
{
    return GetPCurrentThingManager()->GetTypeName(Type);
}
