// CEnginePrimitiveAttachmentManager::SetAttachedPrimitive(CEnginePrimitiveHandle&, const CEnginePrimitive&, const CEnginePrimitiveAttachmentInfo&, const CEnginePrimitiveHandle&, long, unsigned long) -- unless the handle already holds an attached primitive (type 0x2e), create one, point the handle at it and record it in the manager's list; then attach it, releasing the handle when that fails
// Leaf: ?SetAttachedPrimitive@CEnginePrimitiveAttachmentManager@@QAEXAAVCEnginePrimitiveHandle@@ABVCEnginePrimitive@@ABVCEnginePrimitiveAttachmentInfo@@ABV2@JK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B3A180, length 407 bytes, `ret 0x18`.
// Callees: CBase ctor 0x0099A2D0, operator new 0x00BFEA1A, CEngineInternalAttachedPrimitive ctor 0x00B3A910, malloc
//   0x00BFEA0E (list node), ~CEngineInternalAttachedPrimitiveInfo 0x00B3AB10, CEngineInternalAttachedPrimitive::Attach
//   0x00B396E0; the persistent primitive's virtual slots 1 (destroy) and 3 (last handle released).
// Layout: CEnginePrimitiveHandle / CIVCountedPointer as the landed SetChildPrimitive 0x00BBC310 (vptr 0x0122F598,
//   counted object: RefCount +4, primitive type +8); CEngineInternalAttachedPrimitiveInfo as the landed ctor 0x00B3AAE0
//   (vptr 0x012A1AB8, Handle +4); the manager's STLport list<CEngineInternalAttachedPrimitiveInfo> header node pointer
//   at +0x10 (retail body).
// Shape: the list is modelled as STLport (by-value iterator with a copy ctor, push_back -> insert(end(), x) -> create_node)
//   so the callee-saved pushes stay at entry; insert reads position->Prev into a local before linking; the attached
//   primitive is a named pointer local, so `this` for Attach is loaded before the argument pushes.
#include "fable_compiler.h"
extern "C" void* __cdecl malloc(unsigned int size); // 0x00BFEA0E
inline void* __cdecl operator new(unsigned int, void* where) { return where; }

// The shared handle in place of a local model: that model left a copy of the deleting destructor 0x0041C500 here that released nothing.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_SETDATA_FORCEINLINE
#include "engine/CEngineInternalAttachedPrimitive.h"

class CEngineInternalAttachedPrimitiveInfo : public CBaseClass { public:   // vptr 0x012A1AB8
    CEnginePrimitiveHandle Handle;                 // +0x04
    CEngineInternalAttachedPrimitiveInfo() {}
    ~CEngineInternalAttachedPrimitiveInfo();       // 0x00B3AB10
};

template <class T> struct CRetailList {            // STLport list: header node pointer
    struct SNode {
        SNode* Next;
        SNode* Prev;
        T      Value;
    };
    struct iterator {
        SNode* _M_node;
        iterator(SNode* node) : _M_node(node) {}
        iterator(const iterator& other) : _M_node(other._M_node) {}
    };
    SNode* Header;
    iterator end() { return iterator(Header); }
    SNode* create_node(const T& value)
    {
        SNode* node = (SNode*)malloc(sizeof(SNode));
        new (&node->Value) T(value);
        return node;
    }
    iterator insert(iterator position, const T& value)
    {
        SNode* node = create_node(value);
        SNode* prev = position._M_node->Prev;
        node->Prev = prev;
        node->Next = position._M_node;
        prev->Next = node;
        position._M_node->Prev = node;
        return node;
    }
    void push_back(const T& value) { insert(end(), value); }
};

class CEnginePrimitiveAttachmentManager {
public:
    unsigned char _pad[0x10];
    CRetailList<CEngineInternalAttachedPrimitiveInfo> AttachedPrimitives;   // +0x10
    void SetAttachedPrimitive(CEnginePrimitiveHandle& handle, const CEnginePrimitive& primitive,
                              const CEnginePrimitiveAttachmentInfo& info, const CEnginePrimitiveHandle& parent,
                              long boneIndex, unsigned long flags);
};

// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x00B396E0 ?Update@CEngineInternalAttachedPrimitive@@QAE_NABVCEnginePrimitive@@ABVCEnginePrimitiveAttachmentInfo@@ABVCEnginePrimitiveHandle@@JK@Z (was ?Attach@CEngineInternalAttachedPrimitive@@QAE_NABVCEnginePrimitive@@ABVCEnginePrimitiveAttachmentInfo@@ABVCEnginePrimitiveHandle@@JK@Z)
void CEnginePrimitiveAttachmentManager::SetAttachedPrimitive(CEnginePrimitiveHandle& handle, const CEnginePrimitive& primitive,
                                                             const CEnginePrimitiveAttachmentInfo& info,
                                                             const CEnginePrimitiveHandle& parent, long boneIndex,
                                                             unsigned long flags)
{
    if (handle.IsNull() || handle.GetType() != 0x2e) {
        CEngineInternalAttachedPrimitiveInfo attached;
        attached.Handle.SetData(new CEngineInternalAttachedPrimitive());
        handle = attached.Handle;
        AttachedPrimitives.push_back(attached);
    }
    CEngineInternalAttachedPrimitive* attachedPrimitive = static_cast<CEngineInternalAttachedPrimitive*>(&handle.GetData());
    if (!attachedPrimitive->Update(primitive, info, parent, boneIndex, flags))
        handle.Clear();
}