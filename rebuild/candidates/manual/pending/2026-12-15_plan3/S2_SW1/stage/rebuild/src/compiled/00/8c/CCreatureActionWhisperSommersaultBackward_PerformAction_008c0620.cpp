// CCreatureAction_WhisperSommersaultBackward::PerformAction() -- mark the sommersault as landed
// Leaf: ?PerformAction@CCreatureAction_WhisperSommersaultBackward@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C0620 (`mov byte ptr [ecx+114h],1 ; ret`).
// Identity: Ego_r / FableWin ?PerformAction@CCreatureAction_WhisperSommersaultBackward@@UAEXXZ, an RTTI vtable slot of the class (plan 3
//   kit S2_08: the method is virtual and the model gains its vptr; it was a stand-in class with a 0x114-byte pad, owner rule 2026-11-05).
// Layout: Ego_r.pdb Landed (bool) at PDB +0x12C = retail +0x114 (retail CCombatActionBase is 0x114 bytes, PDB 0x12C).
class CCreatureAction_WhisperSommersaultBackward {
public:
    unsigned char _base[0x114 - 4];        // CCombatActionBase after the vptr
    bool Landed;                           // +0x114
    virtual void PerformAction();
};

void CCreatureAction_WhisperSommersaultBackward::PerformAction()
{
    Landed = true;
}
