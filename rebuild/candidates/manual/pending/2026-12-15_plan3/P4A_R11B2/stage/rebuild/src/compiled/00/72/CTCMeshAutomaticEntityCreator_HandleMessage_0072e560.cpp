// CTCMeshAutomaticEntityCreator::HandleMessage(const NTCMessages::CMessageBase&) -- forwards a message of type 5 (mesh replaced) to CatchMessage
// Leaf: ?HandleMessage@CTCMeshAutomaticEntityCreator@@UAEXABVCMessageBase@NTCMessages@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0072E560, length 33 bytes.
// Callees: the message's virtual GetType() (slot 1, +4); CTCMeshAutomaticEntityCreator::CatchMessage(msg) @ 0x0072E4C0.
// P4A_R11B2: the self is the virtual override of CTCBase slot 27 at vftable 0x0123A54C (Ego_r + FableWin
// ?HandleMessage@CTCMeshAutomaticEntityCreator@@UAEXABVCMessageBase@NTCMessages@@@Z; anchor 0x006869B0 ?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z).
// The type-5 message is forwarded as the CMessageOnMeshReplaced that CatchMessage's landed self takes
// (?CatchMessage@CTCMeshAutomaticEntityCreator@@QAEXABUCMessageOnMeshReplaced@@@Z, 0x0072E4C0): the binding follows the self, the old
// stand-in spelling ?CatchMessage@CTCMeshAutomaticEntityCreator@@QAEXPAUCTCMessage@@@Z leaves reloc_bindings.
// Shape: the message pointer is loaded into esi before `this` is saved in edi (argument first), the type compared
// with an immediate, the forward pushes the same esi.
namespace NTCMessages {
class CMessageBase {                                // Ego_r + FableWin: virtual ~CMessageBase (slot 0), virtual GetType (slot 1)
public:
    virtual ~CMessageBase();
    virtual long GetType() const;                   // slot 1 (+0x04)
};
}
struct CMessageOnMeshReplaced : NTCMessages::CMessageBase { };

struct CTCBase_0072e560 {
    virtual ~CTCBase_0072e560();
    unsigned char _pad04[8];
};

struct CTCMeshAutomaticEntityCreator : CTCBase_0072e560 {
    void CatchMessage(const CMessageOnMeshReplaced& msg);   // 0x0072E4C0
    virtual void HandleMessage(const NTCMessages::CMessageBase& msg);
};

void CTCMeshAutomaticEntityCreator::HandleMessage(const NTCMessages::CMessageBase& msg)
{
    if (msg.GetType() == 5)
        CatchMessage(static_cast<const CMessageOnMeshReplaced&>(msg));
}