// CNavBlockedQuadTreeNode::GetMemoryUsage(unsigned long&, unsigned long&, unsigned long&, unsigned long&) const -- a blocked node owns no
//   extra memory: returns 0 and leaves the four counters alone (`xor eax,eax ; ret 10h`)
// Leaf: ?GetMemoryUsage@CNavBlockedQuadTreeNode@@MBEKAAK000@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A76290, 5 bytes; reached only through vftable slot 15.
// NF563 (2026-12-01, NF554-1 slot-named row, slot 15 of vftable 0x0129DD3C, RTTI .?AVCNavBlockedQuadTreeNode@@): onto
//   engine/CNavBlockedQuadTreeNode.h (FABLE_RETAIL_NAV_WIDTH_NODE_DTOR_PASS30 declares the protected virtual const GetMemoryUsage); Ego_r.pdb /
//   FableWin.pdb ?GetMemoryUsage@CNavBlockedQuadTreeNode@@MBEKAAK000@Z. Second check (NF542-2): Ego_r's vftable 0x010C141C gives every slot the
//   same ret N as retail's (18 slots); slot 15 is this member (`ret 10h`) between slot 14 (`ret`) and slot 16 (`ret 8`).
//   Was the row-local stand-in ?M@C00a76290@@QAEHHHHH@Z.
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_NAV_WIDTH_NODE_DTOR_PASS30
#include "stlport/fable_map.h"                 // std::map for the header's AddToIndexTable / SaveToFile declarations
#include "engine/CNavBlockedQuadTreeNode.h"

unsigned long CNavBlockedQuadTreeNode::GetMemoryUsage(unsigned long&, unsigned long&, unsigned long&, unsigned long&) const
{
    return 0;
}
