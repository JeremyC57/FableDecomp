// CTCCreatureItemLevitationBase::CTCCreatureItemLevitationBase(CThing&) -- CTCBase(parent), own vtable, an empty list of levitated items (+0xc) and two cleared words (+0x10, +0x14)
// Leaf: ??0CTCCreatureItemLevitationBase@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCCreatureItemLevitationBase@@QAE@AAVCThing@@@Z).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DE6B6, length 47 bytes.
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800, the STLport list constructor list(const allocator_type&) @ 0x004AB470
// (head word cleared, a 12-byte self-linked sentinel from operator new; manifest "ListNode_AllocateSelfLinked").
// Vtable 0x0124156C = CTCCreatureItemLevitationBase (rtti-vtables.tsv).
// Label correction: the manifest "CTCShotDefinitionProjectile::CTCShotDefinitionProjectile" is propagated.
// Shape: a frame-pointer size TU with pass-through `push dword ptr [ebp+8]` = `// `("s", on)`; the default allocator temporary bound to the list constructor's `const&` lands in the high byte of the
// dead parent-argument slot (`lea eax,[ebp+0Bh]`); the two zero words are initialisers (`and dword ptr [..],0`).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
enum ETCInterfaceType;
class CThing;

struct SAllocator {
    SAllocator() { }
};

struct CLevitatedItemList {                  // STLport list: one word, the sentinel node
    void* m_pNode;
    CLevitatedItemList(const SAllocator& allocator);   // 0x004AB470
};

class CTCCreatureItemLevitationBase : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CTCCreatureItemLevitationBase();   // 0x004DE6ED, called by the deleting destructor 0x004E0968
    enum ELevitationLeaves;
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual CTCCreatureItemLevitationBase::ELevitationLeaves GetLeafType() const = 0;
    virtual void DropItems();
protected:
    virtual long GetMaxNumItems() const = 0;
    virtual void LeafUpdate();
public:
    CLevitatedItemList m_items;              // +0x0c
    long               m_count;              // +0x10
    long               m_current;            // +0x14
    CTCCreatureItemLevitationBase(CThing& parent);
};

CTCCreatureItemLevitationBase::CTCCreatureItemLevitationBase(CThing& parent)
    : CTCBase(parent)
    , m_items(SAllocator())
    , m_count(0)
    , m_current(0)
{
}