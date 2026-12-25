#ifndef FABLE_ENGINE_NTCMESSAGES_CMESSAGEBASE_H
#define FABLE_ENGINE_NTCMESSAGES_CMESSAGEBASE_H
#include "engine/CBaseClass.h"                               // CBaseClass() 0x0099A2D0, ~CBaseClass() 0x0099A2E0
// NTCMessages::CMessageBase: base class of the messages that CTCBase::HandleMessage takes (Ego_r.pdb, FableWin.pdb; RTTI: CBaseClass at +0).
// Class table 0x012398F8: slot 0 the destructor, slot 1 GetType 0x004C6FD0 (?GetType@CMessageBase@NTCMessages@@UBEKXZ, landed). No data members.
// Constructor and destructor are the compiler's own: the class records in Ego_r.pdb and FableWin.pdb mark both as compiler-generated, and 0x0071E130
// calls the two functions of CBaseClass itself. The constructor's body is written out here, so that its home 0x004C6FB0 has a copy with this name.
namespace NTCMessages {
class CMessageBase : public CBaseClass {
public:
    CMessageBase() { }
    virtual unsigned long GetType() const;                   // 0x004C6FD0
};
}
#endif
