// CTCHitOnCollision::~CTCHitOnCollision() -- compiler-generated destructor: free the CollidedList vector block, then ~CTCBase
// Leaf: ??1CTCHitOnCollision@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007C8560, 27 bytes, thiscall, tail jump to CTCBase::~CTCBase 0x00686830.
// Identity (proven): the sole caller 0x007C8543 is the scalar deleting destructor 0x007C8540, slot 0 of vtable 0x0126E7A4
//   (rtti-vtables.tsv, RTTI .?AVCTCHitOnCollision@@ : CTCBase : CBaseClassNonCopyable : CBaseClass). No vtable store inside:
//   the destructor is compiler-generated (Ego_r.pdb ??1CTCHitOnCollision@@UAE@XZ). The member freed (+0x0C) is Ego_r
//   CTCHitOnCollision::CollidedList (vector<CThingGameObject*>). The catalog label "CTCInventoryItem::OnDie" is propagated.
// Callees: free 0x00BFEA14 (STLport allocator<T>::deallocate), CTCBase::~CTCBase 0x00686830 (tail jump).
// Layout: Ego_r.pdb CTCHitOnCollision (0x24 donor, retail 0x20 with the 12-byte STLport vector): CollidedList +0x0C.
// TU: the implicit destructor is written beside the class table. The file of the constructor 0x007C81B0 stores the table; that file is included with no
//   code of its own. Before, this file wrote an empty body for that constructor.
#include "../src/compiled/00/7c/CTCHitOnCollision_CTCHitOnCollision_007c81b0.cpp"
