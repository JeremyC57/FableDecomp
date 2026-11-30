// CNavQuadTree::SetUpMapStructure(const C2DVector* origin, long a, long b, long c) -- store the map origin (unaligned at +7 / +0xb), the three parameters at +0x10 / +0x14 / +0x18 and set the byte at +4
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A762F0, length 48 bytes.
// Leaf: ?SetUpMapStructure@CNavQuadTree@@QAEXABVC2DVector@@MMJ@Z
// NF543 (2026-11-30; item 1, NF542 screen, NF533-1 header test): the self ?SetUpMapStructure@CNavQuadTree@@QAEXPBVC2DVector@@JJJ@Z respelled to the Ego_r.pdb / FableWin.pdb spelling
//   ?SetUpMapStructure@CNavQuadTree@@QAEXABVC2DVector@@MMJ@Z (`const C2DVector&`, R489-3: never null-tested; the two middle parameters float: the +0x10 / +0x14 / +0x18 words take Ego_r.pdb's
//   MapWidth / MapHeight (float) / MapIndex (long) names and types, NF535-5). Old spelling bound by this row only (tracker rec).
// Shape: no frame, the stores through eax/edx, `ret 10h`.
class C2DVector { public: float X, Y; };
#pragma pack(push, 1)
class CNavQuadTree { public:
    long          m_0;
    bool          m_setUp;                         // +0x04
    unsigned char _pad05[2];
    float         m_originX;                       // +0x07 (unaligned)
    float         m_originY;                       // +0x0b
    unsigned char _pad0f;
    float         MapWidth;                        // +0x10 (Ego_r.pdb float MapWidth)
    float         MapHeight;                       // +0x14 (Ego_r.pdb float MapHeight)
    long          MapIndex;                        // +0x18 (Ego_r.pdb long MapIndex)
    void SetUpMapStructure(const C2DVector& origin, float a, float b, long c);
};
#pragma pack(pop)

void CNavQuadTree::SetUpMapStructure(const C2DVector& origin, float a, float b, long c)
{
    m_originX = origin.X;
    m_originY = origin.Y;
    MapWidth = a;
    MapHeight = b;
    MapIndex = c;
    m_setUp = true;
}