// Leaf: ?DestroyMembers@CObject_004e3c6e@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E3C6E, 19 bytes. Catalog name: std::_Dest_val<std::allocator<std::pair<long,CMusicManager::CRegisteredMusicEntry>_>,std::pair<long,CMusicManager::CRegisteredMusicEntry>_>.
// Body: destroy the member at +0xc (std::vector<std::pair<long, CCharString> >::~vector @ 0x004E34B2), then tail-call
// the base CTCBase::~CTCBase @ 0x00686830. __thiscall, this = ecx.
// The +0x0 callee is a polymorphic class destructor, so this is a derived class's destructor body;
// the class itself is not attributed and is named by address.
// wfr3 C01 (u12): the +0xc member is the STLport std::vector<std::pair<long, CCharString> > (FableWin.pdb
//   ??1?$vector@U?$pair@JVCCharString@@@std@@V?$allocator@U?$pair@JVCCharString@@@std@@@2@@std@@QAE@XZ, the landed 0x004E34B2 self),
//   its destructor called out of line (FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE, declaration only), where a local CMap_004e34b2
//   destructor stand-in named it before; the base is engine/CTCBase.h's retail model (FABLE_RETAIL_CTCBASE: vptr, ParentThing,
//   ToBeRemoved, IsInGlobalUpdateTCs; 0xc bytes), replacing the renamed-out-of-the-way header include and the local CTCBase.
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
struct CObject_004e3c6e : CTCBase {
    std::vector<std::pair<long, CCharString> > Second;   // +0xc
    void DestroyMembers();
};

void CObject_004e3c6e::DestroyMembers()
{
    Second.~vector();
    this->CTCBase::~CTCBase();
}
