// CLandscapeBackgroundSubNodeSplitBranch::InvalidateEdge(long a, long b, long c, long d) -- forward the edge invalidation to both embedded tree nodes (+4 and +0xec; CLandscapeBackgroundTreeNode::InvalidateEdge @ 0x00BF67F0)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF6CD0, length 64 bytes.
// Shape: the four arguments kept in eax/ebp/ebx/edi, two calls, `ret 10h`.
// Leaf: ?InvalidateEdge@CLandscapeBackgroundSubNodeSplitBranch@@UAEXJJJW4LANDSCAPE_EDGE_STRIP_SIDE@@@Z
// Name fix (PLAN3 S2_E2U, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CLandscapeBackgroundSubNodeSplitBranch); the local model
//   declares it virtual, with the PDB enum LANDSCAPE_EDGE_STRIP_SIDE fourth parameter (MS forward enum); the callee 0x00BF67F0 keeps its HEAD spelling.
enum LANDSCAPE_EDGE_STRIP_SIDE;                    // MS forward enum (int-sized)
class CLandscapeBackgroundTreeNode { public:              // 0xe8 bytes
    unsigned char _body[0xe8];
    void InvalidateEdge(long a, long b, long c, LANDSCAPE_EDGE_STRIP_SIDE d);   // 0x00BF67F0
};
class CLandscapeBackgroundSubNodeSplitBranch { public:
    virtual void v00();
    CLandscapeBackgroundTreeNode m_nodeA;          // +0x04
    CLandscapeBackgroundTreeNode m_nodeB;          // +0xec
    virtual void InvalidateEdge(long a, long b, long c, LANDSCAPE_EDGE_STRIP_SIDE d);
};

void CLandscapeBackgroundSubNodeSplitBranch::InvalidateEdge(long a, long b, long c, LANDSCAPE_EDGE_STRIP_SIDE d)
{
    m_nodeA.InvalidateEdge(a, b, c, d);
    m_nodeB.InvalidateEdge(a, b, c, d);
}