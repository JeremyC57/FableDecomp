// Leaf: ??0CAmbientEmitter@@QAE@PAUCResourceWorld@@PAX@Z
// Flags: /EHsc
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#include "libpk/PKCTRRedblackTree.h"
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#include "libpk/PKCFrallocStatic.h"


struct CRoot_00c44eb0 {                    // vtable 0x012B1AB0
    virtual void v00();
    PKCTRRedblackTree* m_pNode;               // +4
    CRoot_00c44eb0(PKCTRRedblackTree* node) : m_pNode(node) { }
    ~CRoot_00c44eb0();                     // 0x00C452C0
};

struct CContainer_00c44eb0 : CRoot_00c44eb0 {   // vtable 0x012B7CE8
    PKCTRRedblackTree m_node;                 // +8
    CContainer_00c44eb0() : CRoot_00c44eb0(&m_node), m_node(0) { }
    ~CContainer_00c44eb0();                // 0x00C45750
};



struct CVtable_012b7ca0 {                  // +0x20, 0x30 bytes
    unsigned char _body[0x30];
    CVtable_012b7ca0(void* allocator);   // 0x00C45660
    ~CVtable_012b7ca0();                   // 0x00C456B0
};

struct CArray_00c44eb0 {                   // +0x80
    unsigned char _body[0xc];
    CArray_00c44eb0(long count);           // 0x00C61B90
    ~CArray_00c44eb0();                    // 0x00C61BD0
};

struct COwnerPart_00c44eb0 { long Get1C(); };   // 0x00C1E750
struct COwner_00c44eb0 {
    unsigned char _pad[8];
    COwnerPart_00c44eb0* m_pPart;          // +8
};

struct CResourceTable_00c44eb0 { long Lookup(long key); };   // 0x00C36CF0
struct CRegistry_00c44eb0 {
    virtual void Slot0();
    virtual void Slot4();
    virtual void Slot8();
    virtual void SlotC();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Register(void* entry);    // slot 0x24
};
struct CResourceWorld {
    CResourceTable_00c44eb0* m_pResources; // +0
    unsigned char _pad[0x10];
    CRegistry_00c44eb0 m_registry;         // +0x14
    unsigned char _pad2[0x164 - 0x18];
    long m_resourceKey;                    // +0x164
};

class CAmbientEmitter { public:
    CResourceWorld* m_pWorld;              // +0
    COwner_00c44eb0* m_pOwner;             // +4
    PKCFrallocStatic<PKCTRRedblackNode> m_8;                   // +8
    CVtable_012b7ca0 m_20;                 // +0x20
    CContainer_00c44eb0 m_50;              // +0x50
    CArray_00c44eb0 m_80;                  // +0x80
    void InitializeThingFilters();         // 0x00C44C50 (stand-in member name kept: DECISIONS_W22_RESOLVED item 1)
    void AcquireSounds();                  // 0x00C44CE0 (landed ?AcquireSounds@CAmbientEmitter@@QAEXXZ)
    CAmbientEmitter(CResourceWorld* world, void* owner);    // ??0CAmbientEmitter@@QAE@PAUCResourceWorld@@PAX@Z
};

CAmbientEmitter::CAmbientEmitter(CResourceWorld* world, void* owner)
    : m_pWorld(world), m_pOwner(static_cast<COwner_00c44eb0*>(owner)), m_8(static_cast<COwner_00c44eb0*>(owner)->m_pPart->Get1C()), m_20(&m_8), m_50(),
      m_80(m_pWorld->m_pResources->Lookup(m_pWorld->m_resourceKey))
{
    m_pWorld->m_registry.Register(this);
    InitializeThingFilters();
    AcquireSounds();
}
