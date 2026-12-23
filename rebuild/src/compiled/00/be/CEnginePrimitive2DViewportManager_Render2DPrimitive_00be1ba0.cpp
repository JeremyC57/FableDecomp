// Leaf: ?Render2DPrimitive@CEnginePrimitive2DViewportManager@@UAEXAAVCEngineInternalPrimitiveBase@@AAVCEngineSubPrimitiveChain@@W4ESubPrimitiveType@@@Z
// CEnginePrimitive2DViewportManager::Render2DPrimitive(CEngineInternalPrimitiveBase& primitive, CEngineSubPrimitiveChain& chain, ESubPrimitiveType type) -- wraps the 2D viewport primitive in a new sub-primitive and queues it on the renderer at the depth of the primitive's 2D layer
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BE1BA0, length 98 bytes (112 with padding).
// Callees: the sub-primitive class `operator new` @ 0x00BEB540 (`__fastcall`, size 0x18 in ecx), CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0,
// CEnginePrimitiveRenderer2D::Layer2DToSortDistance(EEngine2DLayer) @ 0x00B4A6A0 (float, on the 2D renderer @ 0x01436E7C),
// the renderer's sub-primitive queue call @ 0x00B84720 (on the primitive renderer @ 0x01436E74; manifest
// "Engine_AddClockVertex" is a gap-scan name). Vtable 0x012A7ED0 = CEngineSubPrimitive2DViewport (rtti-vtables.tsv).
// Shape: `new CEngineSubPrimitive2DViewport(primitive)` with the null-tested inline constructor (CBase call, primitive at
// +0xC, next link +0x10 = 0, then the vtable: the two stores before the derived vtable belong to an inlined
// `__declspec(novtable)` intermediate base -- as init-list members or body assignments of the derived class they sink
// below the vtable store); the queue call's arguments evaluate right to left: `this` (pushed before
// the layer call), the float distance (`push ecx ; fstp [esp]`), the sub-primitive, then the THIRD argument ([esp+20h]): the
// sort-list type, which is CEngineSubPrimitiveRenderer::AddSubPrimitive's first parameter (Ego_r/FableWin
// ?AddSubPrimitive@CEngineSubPrimitiveRenderer@@QAEXW4ESubPrimitiveType@@PAVCEngineSubPrimitiveBase@@MPAVCEnginePrimitiveManager@@@Z);
// the chain (second) is unused, as in the sibling 2D managers' Render2DPrimitive(primitive, chain, type) (`ret 0Ch`).
// NF79 (round 7, q10974): operator new is the base's (both PDBs have ??2CEngineSubPrimitiveBase@@SIPAXI@Z and no derived ??2; engine/
//   CEngineSubPrimitiveBase.h declares it), so the declaration moved from the local derived model to the local base model: binds 0x00BEB540
//   as ??2CEngineSubPrimitiveBase@@SIPAXI@Z (was ??2CEngineSubPrimitive2DViewport). The local CBaseClassNonCopyable / CEngineSubPrimitiveBase
//   models stay (pre-existing; the shared base is not novtable, which the retail vptr stores need).
// NF486 class port (2026-11-29, route B-nobase / R483-1, R484-5): the base is the shared CEnginePrimitiveManager (its engine header under the landed
// define block below, copied from the landed includer 00/ba/CEnginePrimitiveManager_AddEnableConsoleVariable_00bacd80.cpp). CEnginePrimitive2DViewportManager stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#include "engine/CEnginePrimitiveManager.h"
// NF486 (header chain): the row's local class CBaseClassNonCopyable is dropped; the base header's chain defines it

enum EEngine2DLayer { ENGINE_2D_LAYER_DEFAULT = 0 };
enum ESubPrimitiveType { SUB_PRIMITIVE_DEFAULT = 0 };

class CEngineInternalPrimitiveBase { public:
    unsigned char  _pad00[0x90];
    EEngine2DLayer m_layer;                        // +0x90
};

class CEngineSubPrimitiveChain;
class CEnginePrimitive2DViewportManager;

class __declspec(novtable) CEngineSubPrimitiveBase : public CBaseClassNonCopyable { public:   // intermediate base: owns the primitive link
    unsigned char                 _pad04[0x8];
    CEngineInternalPrimitiveBase* m_pPrimitive;    // +0x0C
    CEngineSubPrimitiveBase*      m_pNext;         // +0x10
    CEngineSubPrimitiveBase(CEngineInternalPrimitiveBase& primitive) : m_pPrimitive(&primitive), m_pNext(0) { }
    static void* __fastcall operator new(unsigned int size);   // 0x00BEB540 (Ego_r.pdb / FableWin.pdb ??2CEngineSubPrimitiveBase@@SIPAXI@Z)
    static void __fastcall operator delete(void* object);   // 0x00BEB550
};

struct CEngineSubPrimitive2DViewport : CEngineSubPrimitiveBase {   // vtable 0x012A7ED0, 0x18 bytes
    unsigned long m_unknown14;                     // +0x14
    CEngineSubPrimitive2DViewport(CEngineInternalPrimitiveBase& primitive) : CEngineSubPrimitiveBase(primitive) { }
};

class CEnginePrimitiveRenderer2D { public:
    float Layer2DToSortDistance(EEngine2DLayer layer); // 0x00B4A6A0
};
namespace NEngineInternal { extern CEnginePrimitiveRenderer2D* GPPrimitiveRenderer2D; }   // 0x01436E7C

class CEnginePrimitiveManager;
class CEngineSubPrimitiveRenderer { public:
    void AddSubPrimitive(ESubPrimitiveType type, CEngineSubPrimitiveBase* subPrimitive, float distance,
                         CEnginePrimitiveManager* manager);   // 0x00B84720
};
namespace NEngineInternal { extern CEngineSubPrimitiveRenderer* GPSubPrimitiveRenderer; }   // 0x01436E74 (Ego_d.pdb PUB32; NF83 respelt from g_pPrimitiveRenderer_01436e74)


class CEnginePrimitive2DViewportManager : public CEnginePrimitiveManager  { public:
    void Render2DPrimitive(CEngineInternalPrimitiveBase& primitive, CEngineSubPrimitiveChain& chain, ESubPrimitiveType type);
};

void CEnginePrimitive2DViewportManager::Render2DPrimitive(CEngineInternalPrimitiveBase& primitive, CEngineSubPrimitiveChain& chain,
                                                          ESubPrimitiveType type)
{
    CEngineSubPrimitive2DViewport* subPrimitive = new CEngineSubPrimitive2DViewport(primitive);
    NEngineInternal::GPSubPrimitiveRenderer->AddSubPrimitive(
        type, subPrimitive, NEngineInternal::GPPrimitiveRenderer2D->Layer2DToSortDistance(primitive.m_layer), (CEnginePrimitiveManager*)this);
}