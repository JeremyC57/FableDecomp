// CEnginePrimitiveManager2DParticleGroup::CreateInternalPrimitive(EEnginePrimitiveType type) -- allocates and constructs a 2D particle group primitive (0x108 bytes); null when the allocation fails
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BE1A00, length 121 bytes (128 with padding).
// Callees: operator new @ 0x00BFEA1A, CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase(long type, unsigned long flags)
// @ 0x00B8FF00 (called with (0x20, 0x80000000)), malloc @ 0x00BFEA0E (the two list sentinels). Vtables (rtti-vtables.tsv):
// 0x012A59D4 = CEngineInternalPrimitiveParticleGroup, 0x012A7E3C = CEngineInternalPrimitive2DParticleGroup.
// Shape: `type` is not tested (`ret 4`, `this` unused). The group constructor runs the base constructor, stores the group
// vtable, then builds its members as the landed group destructor @ 0x00BBA140 lays them out: the 4-byte STLport list
// Primitives at +0x48 (sentinel cleared, 0x10-byte node malloc'd and self-linked, then published), the three-pointer CArray
// PrimitiveIDToIterator at +0x4C, the 4-byte list FreePrimitiveIDs at +0x58 (0xC-byte node); the two malloc argument pops
// merge into one `add esp,8`. The 2D group then zeroes its four words +0x5C..+0x68 and stores its own vtable last. One zero
// register (edi) serves the null test and every clear. All three constructors (2D group, group, list) must be
// `__forceinline`: VC7.1 keeps a constructor of this size out of line otherwise.
#include "fable_compiler.h"
#include <stdlib.h>

void* __cdecl operator new(unsigned int size);     // 0x00BFEA1A

class CEngineInternalPrimitiveBase { public:              // engine/CEngineInternalPrimitiveBase.h (PDB, 0x48 bytes): the base constructor takes (type, flags)
    virtual void v00();
    unsigned char _pad04[0x44];                    // +0x04 .. +0x48
    CEngineInternalPrimitiveBase(long type, unsigned long flags);   // 0x00B8FF00
};

template <class T>
struct CRetailSTLportList {                        // STLport list: the sentinel node pointer only
    struct SNode {
        SNode* next;
        SNode* prev;
        T      value;
    };
    SNode* m_node;
    FABLE_FORCEINLINE CRetailSTLportList()
    {
        m_node = 0;
        SNode* node = (SNode*)malloc(sizeof(SNode));
        node->next = node;
        node->prev = node;
        m_node = node;
    }
};

class CEnginePrimitiveHandle { public:                    // 8 bytes: the handle id and the primitive
    long                          m_id;
    CEngineInternalPrimitiveBase* m_pPrimitive;
};

struct CPrimitiveIterator { unsigned char m_used; void* m_pNode; };

#include "engine/CArray.h"

struct CEngineInternalPrimitiveParticleGroup : CEngineInternalPrimitiveBase {   // vtable 0x012A59D4
    CRetailSTLportList<CEnginePrimitiveHandle> Primitives;          // +0x48
    CArray<CPrimitiveIterator>                 PrimitiveIDToIterator;   // +0x4C
    CRetailSTLportList<long>                   FreePrimitiveIDs;    // +0x58
    virtual void v00();
    FABLE_FORCEINLINE CEngineInternalPrimitiveParticleGroup() : CEngineInternalPrimitiveBase(0x20, 0x80000000) { }
};

struct CEngineInternalPrimitive2DParticleGroup : CEngineInternalPrimitiveParticleGroup {   // vtable 0x012A7E3C, 0x108 bytes
    long          m_5c;                            // +0x5C
    long          m_60;                            // +0x60
    long          m_64;                            // +0x64
    long          m_68;                            // +0x68
    unsigned char _rest6c[0x9c];                   // +0x6C .. +0x108 (not initialised here)
    virtual void v00();
    FABLE_FORCEINLINE CEngineInternalPrimitive2DParticleGroup() : m_5c(0), m_60(0), m_64(0), m_68(0) { }
};

enum EEnginePrimitiveType { ENGINE_PRIMITIVE_TYPE_2D_PARTICLE_GROUP = 0x20 };

// NF484 class port (2026-11-28, route B-nobase / R483-1): the base is the shared CEnginePrimitiveManagerParticleGroup (its engine header under the landed
// define block below, copied from the landed includer 00/bb/CEnginePrimitiveManagerParticleGroup_CEnginePrimitiveManagerParticleGroup_00bbbf40.cpp). CEnginePrimitiveManager2DParticleGroup stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERPARTICLEGROUP_CTOR
#include "engine/CArray.h"
#include "engine/CEnginePrimitiveManager.h"
#include "engine/CEnginePrimitiveManagerParticleGroup.h"

class CEnginePrimitiveManager2DParticleGroup : public CEnginePrimitiveManagerParticleGroup  { public:
    CEngineInternalPrimitiveBase* CreateInternalPrimitive(EEnginePrimitiveType type);
};

CEngineInternalPrimitiveBase* CEnginePrimitiveManager2DParticleGroup::CreateInternalPrimitive(EEnginePrimitiveType type)
{
    return new CEngineInternalPrimitive2DParticleGroup;
}