#ifndef FABLE_ENGINE_NTCMESSAGES_CMESSAGEBASE_H
#define FABLE_ENGINE_NTCMESSAGES_CMESSAGEBASE_H
// NTCMessages::CMessageBase: base class of the messages that CTCBase::HandleMessage takes (Ego_r.pdb, FableWin.pdb). Class table 0x012398F8:
// slot 0 the destructor, slot 1 GetType 0x004C6FD0 (?GetType@CMessageBase@NTCMessages@@UBEKXZ, landed). No data members. Declarations only.
namespace NTCMessages {
class CMessageBase {
public:
    virtual ~CMessageBase();
    virtual unsigned long GetType() const;                   // 0x004C6FD0
};
}
#endif
