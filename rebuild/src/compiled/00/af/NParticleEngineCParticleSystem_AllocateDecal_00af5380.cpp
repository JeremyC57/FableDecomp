// NParticleEngine::CParticleSystem::AllocateDecal() -- take a decal from the particle memory (reclaiming the decals of the lowest-priority invisible emitters once if it is exhausted), construct it, append it to the system's decal list and count it; null when no memory can be found
// Leaf: ?AllocateDecal@CParticleSystem@NParticleEngine@@QAEPAVCDecal@2@XZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 35c: the exact PDB symbol (Ego_r.pdb + FableWin.pdb); the catalog carries the name; body unchanged.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF5380, length 176 bytes (manifest label correct).
// Callees: the particle memory allocator @ 0x00AF8B00 (__fastcall size; label "operator_new" -- CDecal's class operator
//          new), NParticleEngine::GetParticleEmitterManager @ 0x00AEAAF0, CParticleEmitterList::ClearLowestPriorityNonVisibleEmitterDecals
//          (CIEngine*) @ 0x00AEAF80 (the manager's list at +0, its engine word at +0x1014), malloc @ 0x00BFEA0E (list node).
// Layout: Ego_r.pdb NParticleEngine::CDecal (0x7c; retail 0x74 with 12-byte CArrays), vtable 0x0129F4FC: SizeFactor[2]
// +0x38, AlphaFactor[2] +0x40, GraphicFrame +0x48, UpdateTimer +0x4c, MinLife +0x50, flag byte +0x58 (bit 1
// SizeCollisionThisFrame, bit 2 AlphaCollisionThisFrame), PrimIDList +0x5c, ParentHandleList +0x68. The retail
// CParticleSystem keeps its STLport decal list head at +0x20 and NoActiveDecals at +0x4c.
// Shape: the raw block is fetched (retrying once after the reclaim) and the decal is built with placement new, whose
// null test folds into the allocation tests; the list append is the inline STLport push_back on a malloc'd node.
#include <new>

extern "C" void* __cdecl malloc(unsigned int size);       // 0x00BFEA0E

class CIEngine;
#include "engine/C3DVector.h"
class CRightHandedSet { public: C3DVector Up; C3DVector Forward; };

template<class T> class CArray { public:                  // retail CArray<T>: three pointers
    T* m_pData;
    T* m_pLast;
    T* m_pEnd;
    CArray() : m_pData(0), m_pLast(0), m_pEnd(0) {}
};
class CEnginePrimitiveHandle;

namespace NParticleEngine {                // NF173 q11966: the existing local model in its Ego_r.pdb namespace (in place)
class CParticleEmitterList {
public:
    void ClearLowestPriorityNonVisibleEmitterDecals(CIEngine* engine);   // 0x00AEAF80
};
}
// NF158 (q4754): in-place respell of the row's existing local model (same class token, now `class` in its PDB namespace).
//   0x00AEAAF0 is Ego_r.pdb / FableWin.pdb ?GetParticleEmitterManager@NParticleEngine@@YIAAVCParticleEmitterManager@1@XZ (free
//   __fastcall, reference return); FableWin.pdb names the inline CParticleEmitterManager::ClearLowestPriorityNonVisibleEmitterDecals() expanded here
//   (`ActiveEmitters.ClearLowestPriorityNonVisibleEmitterDecals(PEngine)`). NF173 moves the local CParticleEmitterList into NParticleEngine with its self row; formerly global because the self row defined the
//   non-namespaced spelling this row binds (moving it would split the address).
namespace NParticleEngine {
class CParticleEmitterManager {
public:
    CParticleEmitterList ActiveEmitters;           // +0x0000
    unsigned char        _pad[0x1010];
    CIEngine*            PEngine;                  // +0x1014
};
CParticleEmitterManager& FABLE_FASTCALL GetParticleEmitterManager();   // 0x00AEAAF0
}

// operator new 0x00AF8B00 is the class static NParticleEngine::CDecal::operator new (declared in the class below)

namespace NParticleEngine {
class CDecal {                                     // vtable 0x0129F4FC
public:
    C3DVector         Position;                    // +0x04
    CRightHandedSet   RHSet;                       // +0x10
    long              Lifetimer;                   // +0x28
    float             CreationTime;                // +0x2c
    long              MaxLife;                     // +0x30
    unsigned char     FlickerIndex;                // +0x34
    unsigned char     FlickerTimeOffset;           // +0x35
    float             SizeFactor[2];               // +0x38
    float             AlphaFactor[2];              // +0x40
    float             GraphicFrame;                // +0x48
    long              UpdateTimer;                 // +0x4c
    float             MinLife;                     // +0x50
    float             MinSize;                     // +0x54
    bool              Active : 1;                  // +0x58
    bool              SizeCollisionThisFrame : 1;
    bool              AlphaCollisionThisFrame : 1;
    bool              LandscapeOnlyDecal : 1;
    CArray<CArray<long> >                  PrimIDList;         // +0x5c
    CArray<CEnginePrimitiveHandle>         ParentHandleList;   // +0x68
    CDecal()
        : GraphicFrame(0)
        , UpdateTimer(0)
    {
        SizeCollisionThisFrame = false;
        AlphaCollisionThisFrame = false;
        MinLife = 0;
        SizeFactor[0] = 1.0f;
        SizeFactor[1] = 1.0f;
        AlphaFactor[0] = 1.0f;
        AlphaFactor[1] = 1.0f;
    }
    static void* __fastcall operator new(unsigned int size);   // 0x00AF8B00 ??2CDecal@NParticleEngine@@SIPAXI@Z (Ego_r + FableWin)
    virtual void Delete();
};

template <class T> struct SListNode {
    SListNode* _M_next;
    SListNode* _M_prev;
    T          _M_data;
};

template <class T> struct CRetailList {            // STLport list: one word, the sentinel node
    struct iterator {
        SListNode<T>* _M_node;
        iterator(SListNode<T>* n) : _M_node(n) {}
        iterator(const iterator& o) : _M_node(o._M_node) {}
    };
    SListNode<T>* _M_node;
    iterator end() { return iterator(_M_node); }
    SListNode<T>* _M_create_node(const T& x)
    {
        SListNode<T>* node = (SListNode<T>*)malloc(sizeof(SListNode<T>));
        new (&node->_M_data) T(x);
        return node;
    }
    void insert(iterator position, const T& x)
    {
        SListNode<T>* node = _M_create_node(x);
        SListNode<T>* n = position._M_node;
        SListNode<T>* previous = n->_M_prev;
        node->_M_next = n;
        node->_M_prev = previous;
        previous->_M_next = node;
        n->_M_prev = node;
    }
    void push_back(const T& x) { insert(end(), x); }
};

class CParticleSystem {
public:
    void*                m_vtable;                 // +0x00
    void*                PParentEmitter;           // +0x04
    CIEngine*            PEngine;                  // +0x08
    unsigned char        Components[0x10];         // +0x0c
    CRetailList<void*>   Particles;                // +0x1c
    CRetailList<CDecal*> Decals;                   // +0x20
    unsigned char        UpdateParameters[0x24];   // +0x24
    long                 NoActiveParticles;        // +0x48
    long                 NoActiveDecals;           // +0x4c
    CDecal* AllocateDecal();
};

CDecal* CParticleSystem::AllocateDecal()
{
    CDecal* decal = new CDecal;
    if (decal == 0) {
        CParticleEmitterManager& manager = GetParticleEmitterManager();
        manager.ActiveEmitters.ClearLowestPriorityNonVisibleEmitterDecals(manager.PEngine);
        decal = new CDecal;
    }
    if (decal) {
        Decals.push_back(decal);
        ++NoActiveDecals;
    }
    return decal;
}
}