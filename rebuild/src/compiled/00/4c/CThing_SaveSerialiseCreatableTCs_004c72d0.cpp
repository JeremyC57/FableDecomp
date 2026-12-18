// CThing::SaveSerialiseCreatableTCs(CCharString& out) -- forbids adding components, appends a `CreateTC "<name>";` line for every live component that reports itself creatable, then permits adding components again
// Leaf: ?SaveSerialiseCreatableTCs@CThing@@IBEXAAVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C72D0, 159 bytes (+17 int3). `ret 4`.
// Callees: CTCBase virtual slot 19 (+0x4C, bool) and slot 22 (+0x58, CCharString by hidden pointer) on each component,
//          operator+(const char*, const CCharString&) 0x0099F690 and operator+(const CCharString&, const char*) 0x0099F600
//          (`__fastcall`: hidden result in ecx, the first operand in edx), CCharString::operator+=(const CCharString&)
//          0x0099F0A0, ~CCharString 0x0099EAE0 (x3). Strings: "CreateTC \"" @ 0x01239900, "\";\r\n" @ 0x0123990C.
// Shape: AddingTCsPermitted is bit 6 of the +0x93 flag byte (`and cl,0BFh` store before the loop, `or ..,40h` after);
//        Components {type, component} pairs at +0x44/+0x48 with the last pointer re-read after each pass; the component
// Naming (PLAN7 Q2 class:CThing): now on engine/CThing.h with FABLE_RETAIL_CTHING_SAVE, which declares the protected const member as
//   Ego_r / FableWin spell it (?SaveSerialiseCreatableTCs@CThing@@IBEXAAVCCharString@@@Z; caller 0x004C9120 CThing::Save). The
//   AddingTCsPermitted stores go through a const_cast of `this` (the member is const in both PDBs and retail writes the bit).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_SERIALISE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_SAVE
#define FABLE_RETAIL_CTHING_LOADSINGLE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"

void CThing::SaveSerialiseCreatableTCs(CCharString& data) const
{
    const_cast<CThing*>(this)->AddingTCsPermitted = false;
    for (CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> >::const_iterator it = Components.begin();
         it != Components.end(); ++it) {
        if (it->second->IsSerialiseCreatable()) {
            CTCBase* tc = it->second;
            if (!tc->IsToBeRemoved())
                data += "CreateTC \"" + tc->GetClassTypeName() + "\";\r\n";
        }
    }
    const_cast<CThing*>(this)->AddingTCsPermitted = true;
}
