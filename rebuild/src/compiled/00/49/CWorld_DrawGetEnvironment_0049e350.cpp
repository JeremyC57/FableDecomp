// Leaf: ?DrawGetEnvironment@CWorld@@UBEPBVCIDrawEnvironment@@XZ
// CWorld::DrawGetEnvironment  0x0049e350
// mov eax, [ecx+0x14]; ret  -> returns member pointer at offset 0x14
class CIDrawEnvironment;

class CWorld {
public:
    // N3 S1_LV1: the RTTI slot self ?DrawGetEnvironment@CWorld@@UBEPBVCIDrawEnvironment@@XZ (Ego_r + FableWin): virtual const; the vptr is +0.
    virtual const CIDrawEnvironment* DrawGetEnvironment() const;
    char pad_0x04[0x10];
    CIDrawEnvironment* m_drawEnvironment; // +0x14
};

const CIDrawEnvironment* CWorld::DrawGetEnvironment() const
{
    return m_drawEnvironment;
}