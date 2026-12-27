// CAIStateGroup_BuyFromSeller::CAIStateGroup_BuyFromSeller() -- default constructor
// Leaf: ??0CAIStateGroup_BuyFromSeller@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00919A40, length 39 bytes (+ int3 padding).
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0, CCharString::CCharString() @ 0x0099E4B0 (the Name member at +0xc). Class tables: CAIStateGroupBase 0x01288C60, then
//   CAIStateGroup_BuyFromSeller 0x0128FF0C. FrameLastBought (+0x14) is zeroed last. The constructors of CAIStateGroupBase and of the template between are expanded here.
// Class (account C, 2026-12-27; a form that account A compiled): on engine/CAIStateGroup_BuyFromSeller.h. The class tables 0x01288C60, 0x01289890 and 0x0128FF0C have all 14 slots of
//   Fable.exe. Before, a local model over the base with the destructor as its only virtual function, without the template.
// Options: Fable.exe has the functions of the two base classes built for size (0x008FD255, 0x008FD29B, 0x008FDA12, 0x008FDA2E) and this constructor and 0x0091A570 for speed, so the
//   classes stand under the size option and the constructor does not.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_IMPLICIT_CTOR
#define FABLE_RETAIL_CAISTATEGROUP_WORKBASE_CTOR_DECL
#define FABLE_RETAIL_BUY_FROM_SELLER_UPDATE_PASS30
#define FABLE_RETAIL_CAISTATEGROUP_BUYFROMSELLER_VIRTUALS
#define FABLE_RETAIL_CAISTATEGROUP_BUYFROMSELLER_ALLOC_DECLS
#include "engine/CAIStateGroup_WorkBase.h"
// Fidelity: scaffolding, not retail; the PDBs mark this constructor compiler-generated. Written here it is built for size, 18 bytes as 0x008FDA12; the compiler's own takes the speed
//   option of the constructor below that uses it and comes out with 26 to 32 bytes.
template<> inline CAIStateGroup_WorkBase<CAIStateGroupBase>::CAIStateGroup_WorkBase() { }
#include "engine/CAIStateGroup_BuyFromSeller.h"
#pragma optimize("", on)
// Fidelity: scaffolding, not retail; with one level of expansion the deleting destructor of this class calls ~CAIStateGroup_WorkBase 0x008FDA24, as 0x0091A570 does; without the line
//   it calls ~CAIStateGroupBase 0x008FD288. The constructor below is the same either way.
#pragma inline_depth(1)

CAIStateGroup_BuyFromSeller::CAIStateGroup_BuyFromSeller()
    : FrameLastBought(0)
{
}
