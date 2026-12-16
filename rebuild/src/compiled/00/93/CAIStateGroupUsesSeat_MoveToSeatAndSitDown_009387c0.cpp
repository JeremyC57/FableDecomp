// CAIStateGroup_UsesSeat::MoveToSeatAndSitDown(EMovementType) -- walk to the seat, then sit
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009387C0, length 43 bytes (+ int3 padding).
// Callees: CAIStateGroup_UsesSeat::MoveToSeat(EMovementType) @ 0x009385F0,
// CAIStateGroup_UsesSeat::SitInSeat() @ 0x00938380.
// Shape: `MoveToSeat(type) && SitInSeat()` -- the int-typed `&&` of two bool calls materialises as
// `mov eax,1` / shared `xor eax,eax` (full register); the movement type is a plain 4-byte value
// re-pushed from the argument slot (`ret 4`). The base is modelled locally.
// Leaf: ?MoveToSeatAndSitDown@CAIStateGroup_UsesSeat@@IAE_NW4EMovementType@@@Z
// Name fix (PLAN3 S2_STX, Ego_r.pdb / FableWin.pdb ?MoveToSeatAndSitDown@CAIStateGroup_UsesSeat@@IAE_NW4EMovementType@@@Z, as 0x0090F740 / 0x00945BD0
//   bind it): protected, taking the enum EMovementType (MS forward enum, int-sized); the callee MoveToSeat 0x009385F0 takes its PDB spelling too
//   (P4A_F1B: ?MoveToSeat@CAIStateGroup_UsesSeat@@IAE_NW4EMovementType@@@Z).
enum EMovementType;                                // MS forward enum (int-sized)

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    unsigned char _pad[0x10];                   // PBrain, ScriptAIPriority, Name, flags (+0x4..+0x13)
};

struct CAIStateGroup_UsesSeat : CAIStateGroupBase {
protected: bool MoveToSeat(EMovementType movementType); public:   // 0x009385F0 (Ego_r + FableWin: protected, EMovementType)
    // Name fix (NF239, 2026-11-22, CODEXP27 L88): protected in Ego_r + FableWin (?SitInSeat@CAIStateGroup_UsesSeat@@IAE_NXZ, the self
    //   row 0x00938380's leaf); was public (QAE).
protected:
    bool SitInSeat();                               // 0x00938380
public:
protected:
    bool MoveToSeatAndSitDown(EMovementType movementType);
};

bool CAIStateGroup_UsesSeat::MoveToSeatAndSitDown(EMovementType movementType)
{
    return MoveToSeat(movementType) && SitInSeat();
}