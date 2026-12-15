// CNavSwitchableLeafNode::GetMemoryUsage(long& nodes, long& a, long& leaves, long& b) const -- count one node and one leaf in the first and third counters, and report this node's bytes: four per neighbour (count byte +0x18), four per 16-byte entry of the vector at +0x20..+0x28, plus 48
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A76550, length 48 bytes.
// Leaf: ?GetMemoryUsage@CNavSwitchableLeafNode@@MBEKAAK000@Z
// Name fix (PLAN3 S2_E2T, RTTI vtable slot + Ego_r.pdb): the member is virtual in retail (its vftable slot, RTTI class CNavSwitchableLeafNode); the local model
//   declares it protected virtual const, taking four unsigned long& counters, with the vptr word taking the first 4 bytes of the old leading pad (same layout).
// Shape: no frame, the vector size by `sar eax,4`, the sum folded into `lea eax,[ecx+eax*4+0Ch] ; shl eax,2`, `ret 10h`.
struct SSwitchEntry_00a76550 { unsigned char m_body[16]; };

class CNavSwitchableLeafNode { public:
    unsigned char         _pad00[0x14];
    char                  m_noNeighbours;          // +0x18
    unsigned char         _pad19[7];
    SSwitchEntry_00a76550* m_first;                // +0x20
    SSwitchEntry_00a76550* m_24;
    SSwitchEntry_00a76550* m_last;                 // +0x28
protected:
    virtual unsigned long GetMemoryUsage(unsigned long& nodes, unsigned long& a, unsigned long& leaves, unsigned long& b) const;
};

unsigned long CNavSwitchableLeafNode::GetMemoryUsage(unsigned long& nodes, unsigned long& a, unsigned long& leaves, unsigned long& b) const
{
    ++nodes;
    ++leaves;
    return ((long)m_noNeighbours + (m_last - m_first) * 4 + 12) * 4;
}