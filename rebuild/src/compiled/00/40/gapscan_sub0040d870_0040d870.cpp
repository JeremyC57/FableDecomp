// Leaf: ?get@?$scoped_ptr@VCDisplayEngine@@@boost@@QBEPAVCDisplayEngine@@XZ
// Name: the getter that 0x00407370 calls on CMainGameComponent::PDisplayEngine, a boost::scoped_ptr<CDisplayEngine> (FableWin.pdb and Ego_r.pdb member type).
//   Descriptive: no PDB lists the instance.
// Member getter at this+0x0. __fastcall this=ecx. pack(1) keeps the field at
// the retail byte offset (natural alignment would shift an odd one).
#define FABLE_RETAIL_SCOPED_PTR
#include "boost/scoped_ptr.h"
struct T {
    int field;
    int GetIntMember_0040d870();
};
#pragma pack(pop)
class CDisplayEngine;
template CDisplayEngine* boost::scoped_ptr<CDisplayEngine>::get() const;