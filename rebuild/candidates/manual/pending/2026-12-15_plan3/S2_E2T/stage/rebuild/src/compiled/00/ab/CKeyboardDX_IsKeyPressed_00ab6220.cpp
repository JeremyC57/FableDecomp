// Leaf: ?IsKeyPressed@CKeyboardDX@@UAE_NW4EInputKey@@@Z
// Name fix (PLAN3 S2_E2T, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CKeyboardDX); the local model
//   declares it public virtual, taking EInputKey (MS forward enum, as engine/CMouse.h), with the vptr word taking the first 4 bytes of the old leading pad (same layout).
enum EInputKey;                                    // MS forward enum (engine/CInputEvent.h defines it)
struct CKeyboardDX {
    char pad0[0x3418];
    unsigned char keyStates[0x100];   // at 0x341c
    unsigned short keyMap[0x100];      // at 0x351c
    virtual bool IsKeyPressed(EInputKey key);
};

bool CKeyboardDX::IsKeyPressed(EInputKey key)
{
    if (this->keyStates[ this->keyMap[key] ])
        return true;
    return false;
}