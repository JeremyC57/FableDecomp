// Leaf: ?ReapplyControlScheme@CGamePlayerInterface@@QAEXXZ
class CGamePlayerInterface { public:
    unsigned char unused[0x7a4]; int control_scheme;
    void SetControlScheme(long value);
    void ReapplyControlScheme();
};
void CGamePlayerInterface::ReapplyControlScheme() { SetControlScheme(control_scheme); }