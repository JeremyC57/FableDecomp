#ifndef FABLE_ENGINE_NTCMESSAGES_CMESSAGEONMESHREPLACED_H
#define FABLE_ENGINE_NTCMESSAGES_CMESSAGEONMESHREPLACED_H
// NTCMessages::CMessageOnMeshReplaced : CMessageBase. Class table 0x0126CB54 with 2 slots. Class records of Ego_r.pdb and FableWin.pdb, which are the
// same: no members. Both PDBs mark the destructor as the compiler's. Size 4. The constructor is written in the class: in FableWin.pdb it is function
// 14 of tc_graphic_appearance_replaceable_mesh.obj, directly behind ReplaceMeshByIndex, its only user.
#include "rebuild_abi.h"
#include "engine/NTCMessages_CMessageBase.h"
namespace NTCMessages {
class CMessageOnMeshReplaced : public CMessageBase {
public:
    static unsigned long FABLE_FASTCALL StatGetType();
    virtual unsigned long GetType() const;                                   // 1 0x007A6670
    CMessageOnMeshReplaced() { }                                             // 0x007A6650, expanded in 0x007A69F0
};
}
FABLE_STATIC_ASSERT(sizeof(NTCMessages::CMessageOnMeshReplaced) == 4);
#endif // FABLE_ENGINE_NTCMESSAGES_CMESSAGEONMESHREPLACED_H
