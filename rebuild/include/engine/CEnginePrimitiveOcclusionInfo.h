#ifndef FABLE_ENGINE_CENGINEPRIMITIVEOCCLUSIONINFO_H
#define FABLE_ENGINE_CENGINEPRIMITIVEOCCLUSIONINFO_H
#include "engine/CIVCountedPointeeBase.h"
#include "engine/CArray.h"
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONINFO_ADDOCCLUSIONTEST
// Opt-in (bwf1 / agentC2, row 0x00BB3E80): FableWin.pdb inline ?AddOcclusionTest@CEnginePrimitiveOcclusionInfo@@QAEXK@Z (24 debug instructions)
// and the private ?ClearHandles@CEnginePrimitiveOcclusionInfo@@AAEXXZ (13; Ego_r.pdb out-of-line copy 0x009D01F0), expanded at
// 0x00BB3F3B..0x00BB3FA7 (no retail out-of-line copy). The row defines AddOcclusionTest's body (it reads g_pOcclusionManager).
class CEnginePrimitiveOcclusionInfo:public CIVCountedPointeeBase {public:CEnginePrimitiveOcclusionInfo();virtual ~CEnginePrimitiveOcclusionInfo();
 void AddOcclusionTest(unsigned long handle);
private:
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONINFO_CLEARHANDLES_DECL_ONE
 // Opt-in (row 0x00B2F8E0), off by default: declaration only; engine_primitive_occlusion.cpp has the body (FableWin.pdb lines 36-41), the row calls 0x00B2F8B0.
 void ClearHandles();
#endif
#ifndef FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONINFO_CLEARHANDLES_DECL_ONE
 void ClearHandles() { OcclusionTestHandles.clear(); }
#endif
#else
class CEnginePrimitiveOcclusionInfo:public CIVCountedPointeeBase {public:CEnginePrimitiveOcclusionInfo();virtual ~CEnginePrimitiveOcclusionInfo();private:
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONINFO_MANAGER_FRIEND
// Opt-in (row 0x00B2FAC0): FableWin.pdb (debug build, nothing inlined) has no accessor for InvisibleFrames, and 0x00B2FAC0 reads +8 directly.
friend class CEnginePrimitiveOcclusionManager;
#endif
long InvisibleFrames;CArray<unsigned long> OcclusionTestHandles;bool Seen;unsigned long TestFrame;};
FABLE_STATIC_ASSERT_AT(6, sizeof(CEnginePrimitiveOcclusionInfo)==0x20);
#endif
