// Leaf: ??1CAmbientEmitter@@QAE@XZ
// Flags: /EHsc
class CAmbientEmitter;
struct CRegistry_00c44f80 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07();
    virtual void Remove(CAmbientEmitter* filters);   // slot 8
};

struct COwner_00c44f80 {
    unsigned char _pad[0x14];
    CRegistry_00c44f80 m_registry;         // +0x14
};



// Binder port (NFB16 pkctr, 2026-12-08): the tree member is the shared libpk/PKCTRRedblackTree.h class (was a local
//   non-virtual model of the same name); its out-of-line destructor 0x00C19250 is called directly as ??1PKCTRRedblackTree@@UAE@XZ
//   (was ??1PKCTRRedblackTree@@QAE@XZ).
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#include "libpk/PKCTRRedblackTree.h"
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#include "libpk/PKCFrallocStatic.h"


struct CRoot_00c44f80 {                    // vtable 0x012B1AB0: the root owns the vptr and the node pointer
    virtual void v00();
    PKCTRRedblackTree* m_pNode;               // +4
    ~CRoot_00c44f80() { }
};

struct CContainerA_00c44f80 : CRoot_00c44f80 {   // vtable 0x012B7CA0
    PKCTRRedblackTree m_node;                 // +8
    ~CContainerA_00c44f80() { }
};

struct CContainerB_00c44f80 : CRoot_00c44f80 {   // vtable 0x012B7CE8
    PKCTRRedblackTree m_node;                 // +8
    ~CContainerB_00c44f80() { }
};

struct CLast_00c44f80 {                    // +0x80
    unsigned char _body[0x10];
    ~CLast_00c44f80();                     // 0x00C61BD0
};

class CAmbientEmitter { public:
    COwner_00c44f80* m_pOwner;             // +0
    long m_4;
    PKCFrallocStatic<PKCTRRedblackNode> m_first;               // +8
    CContainerA_00c44f80 m_streams;        // +0x20
    CContainerB_00c44f80 m_filters;        // +0x50
    CLast_00c44f80 m_last;                 // +0x80
    void ReleaseSounds();                  // 0x00C44B80 (landed ?ReleaseSounds@CAmbientEmitter@@QAEXXZ)
    void ClearEvents();                    // 0x00C44D30 (landed ?ClearEvents@CAmbientEmitter@@QAEXXZ)
    ~CAmbientEmitter();
};

CAmbientEmitter::~CAmbientEmitter()
{
    ReleaseSounds();
    ClearEvents();
    m_pOwner->m_registry.Remove(this);
}
