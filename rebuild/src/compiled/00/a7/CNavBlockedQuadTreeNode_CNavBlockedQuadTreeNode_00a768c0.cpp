// Leaf: ??0CNavBlockedQuadTreeNode@@QAE@EE@Z
// CNavBlockedQuadTreeNode::CNavBlockedQuadTreeNode(unsigned char c, unsigned char d) -- the CANavQuadTreeNode base inline (CBaseClassNonCopyable @ 0x0099A2F0; x and y set to -1.0f, the bytes +0xc / +0xd from the arguments, +0xe / +0xf set), then this class's vtable (0x0129DD3C)
// Name fix (PLAN3 S2_SIG1), signature on the existing model; bytes unchanged:
//   the self: ??0CNavBlockedQuadTreeNode@@QAE@_N0@Z -> ??0CNavBlockedQuadTreeNode@@QAE@EE@Z (Ego_r + FableWin)
//   inline helper (no address, map only): ??0CANavQuadTreeNode@@QAE@MM_N0@Z -> ??0CANavQuadTreeNode@@QAE@MMEE@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A768C0, length 64 bytes.
// Vtable 0x0129DD3C names the class. Shape: `this` in esi, -1.0f through one integer register for both stores, the vtable store sunk below the member stores, `ret 8`.
// NF181 (2026-11-20, q11902): the local CBaseClassNonCopyable default ctor is protected (Ego_r.pdb / FableWin.pdb
//   ??0CBaseClassNonCopyable@@IAE@XZ, engine/CBaseClassNonCopyable.h); access only, was public (QAE).
struct CBaseClassNonCopyable {
    virtual void v00();
    protected: CBaseClassNonCopyable(); public:                       // 0x0099A2F0
};
class CANavQuadTreeNode : public CBaseClassNonCopyable { public: // vtable 0x0129CBBC
    virtual void v00();
    float m_x;                                     // +0x04
    float m_y;                                     // +0x08
    unsigned char QuadTreeLevel;                             // +0x0c
    unsigned char NavLayer;                                  // +0x0d
    bool  LeafNode;                                     // +0x0e
    bool  Blocked;                                     // +0x0f
    CANavQuadTreeNode(float x, float y, unsigned char c, unsigned char d) : CBaseClassNonCopyable(), m_x(x), m_y(y), QuadTreeLevel(c), NavLayer(d), LeafNode(true), Blocked(true) { }
};

class CNavBlockedQuadTreeNode : public CANavQuadTreeNode { public:   // vtable 0x0129DD3C
    virtual void v00();
    CNavBlockedQuadTreeNode(unsigned char c, unsigned char d);
};

CNavBlockedQuadTreeNode::CNavBlockedQuadTreeNode(unsigned char c, unsigned char d)
    : CANavQuadTreeNode(-1.0f, -1.0f, c, d)
{
}