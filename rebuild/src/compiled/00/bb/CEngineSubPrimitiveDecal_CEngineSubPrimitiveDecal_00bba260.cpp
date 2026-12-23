// CEngineSubPrimitiveDecal::CEngineSubPrimitiveDecal(CEngineInternalPrimitiveDecal* parent) -- the sub-primitive base (parent kept, no next sub-primitive) and this class's vtable
// Leaf: ??0CEngineSubPrimitiveDecal@@QAE@PAVCEngineInternalPrimitiveDecal@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BBA260, 34 bytes, thiscall, `ret 4`, returns this.
// Identity (proven): stores vtable 0x012A5ADC (RTTI .?AVCEngineSubPrimitiveDecal@@ : CEngineSubPrimitiveBase : CBaseClassNonCopyable : CBaseClass);
//   FableWin.pdb ??0CEngineSubPrimitiveDecal@@QAE@PAVCEngineInternalPrimitiveDecal@@@Z; no direct callers.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0.
// Shape (family K056, representative 0x00B98B10): CEngineSubPrimitiveBase's inline constructor (Ego_r.pdb members: Parent +0x0C,
//   NextSubPrimitive +0x10 cleared; RenderFlags / Alpha / Manager left for the renderer); the base's own vptr store is dead
//   and dropped, leaving only the derived one.
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
class CBaseClassNonCopyable : public CBaseClass {
protected:
    CBaseClassNonCopyable();                             // 0x0099A2F0
    virtual ~CBaseClassNonCopyable();
};
// RTTI: CEngineInternalPrimitiveDecal : CEngineInternalPrimitiveBase at offset 0 (members not touched here)
class CEngineInternalPrimitiveBase { };
class CEngineInternalPrimitiveDecal : public CEngineInternalPrimitiveBase { };
class CEnginePrimitiveManager;
class CEngineSubPrimitiveBase : public CBaseClassNonCopyable {   // Ego_r.pdb, 0x18 bytes
public:
    static void __fastcall operator delete(void* object);   // 0x00BEB550
    CEngineSubPrimitiveBase(CEngineInternalPrimitiveBase* parent) : Parent(parent), NextSubPrimitive(0) { }
    unsigned long RenderFlags;                           // +0x04
    unsigned char Alpha;                                 // +0x08
    CEngineInternalPrimitiveBase* Parent;                // +0x0C
    CEngineSubPrimitiveBase* NextSubPrimitive;           // +0x10
    CEnginePrimitiveManager* Manager;                    // +0x14
};
class CEngineSubPrimitiveDecal : public CEngineSubPrimitiveBase {
public:
    CEngineSubPrimitiveDecal(CEngineInternalPrimitiveDecal* parent);
};
CEngineSubPrimitiveDecal::CEngineSubPrimitiveDecal(CEngineInternalPrimitiveDecal* parent)
    : CEngineSubPrimitiveBase(parent)
{
}