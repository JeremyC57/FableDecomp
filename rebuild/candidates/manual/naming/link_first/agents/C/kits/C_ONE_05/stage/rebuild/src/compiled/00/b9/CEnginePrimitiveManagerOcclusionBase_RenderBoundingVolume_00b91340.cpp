// Leaf: ?RenderBoundingVolume@CEnginePrimitiveManagerOcclusionBase@@UAEXAAVCEngineSubPrimitiveBase@@@Z
// CEnginePrimitiveManagerOcclusionBase::RenderBoundingVolume(CEngineSubPrimitiveBase&)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B91340, oracle length 16 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  mov eax,[esp+4] ; mov edx,[eax+0Ch] ; mov [esp+4],edx ; jmp RenderBoundingBox
// The sub-primitive overload just forwards to the parent-primitive overload
// (0x00B91140, manifest: RenderBoundingBox(CEngineInternalPrimitiveBase*)). VC7.1 turns the
// forward into a tail jump because both are __fastcall with one 4-byte stack argument: it
// overwrites the incoming argument slot with sub.Parent and jumps.
// Member evidence: Ego_r.pdb CEngineSubPrimitiveBase +0x0C = CEngineInternalPrimitiveBase* Parent.

class CEngineInternalPrimitiveBase;

class CEngineSubPrimitiveBase { public:
    void*                         __vftable;    // +0x00
    unsigned long                 RenderFlags;  // +0x04 (PDB)
    unsigned char                 Alpha;        // +0x08 (PDB)
    unsigned char                 _pad_0x09[3];
    CEngineInternalPrimitiveBase* Parent;       // +0x0C (PDB) owning internal primitive
};

// NF484 class port (2026-11-28, route B-nobase / R483-1): the base is the shared CEnginePrimitiveManager (its engine header under the landed
// define block below, copied from the landed includer 00/ba/CEnginePrimitiveManager_AddEnableConsoleVariable_00bacd80.cpp). CEnginePrimitiveManagerOcclusionBase stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#include "engine/CEnginePrimitiveManager.h"

struct CEnginePrimitiveManagerOcclusionBase : public CEnginePrimitiveManager  {
    // 0x00B91140: draws the occlusion bounding box of one internal primitive (not in this TU).
    protected: void RenderBoundingBox(class CEngineInternalPrimitiveOcclusionBase & primitive); public:
    // 0x00B91340: this TU.
    void RenderBoundingVolume(CEngineSubPrimitiveBase& subPrimitive);
};

void CEnginePrimitiveManagerOcclusionBase::RenderBoundingVolume(CEngineSubPrimitiveBase& subPrimitive)
{
    // A sub-primitive has no volume of its own; draw the parent's box.
    RenderBoundingBox(*(class CEngineInternalPrimitiveOcclusionBase*)(subPrimitive.Parent));
}