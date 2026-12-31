// Leaf: ?RenderWithOcclusion@CLandscapeBackgroundPatch@@AAEXAAJAA_N@Z
// CLandscapeBackgroundPatch::RenderWithOcclusion(long& queryHandle, bool& occluded) -- render a landscape patch under hardware occlusion queries: with occlusion off just render; with no pending query render inside a new query; otherwise, if last frame's query found no pixels, draw the patch's bounding box as the next query (clearing the parent chain's visibility the first time), else render it again inside a new query
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BE79D0, 526 bytes (+ int3 padding), `ret 8`.
// Callees: CLandscapeBackgroundPatch::Render(bool) 0x00BE6F70; on the occlusion manager global 0x01436E5C: BeginQuery 0x00B8D090 and
//   EndQuery(long) 0x00B8D0A0 (empty in retail; byte-identical bodies carry propagated labels), GetResult(unsigned long, bool)
//   0x00B8D0B0 (manifest label "CEngineInternalPrimitiveBase::AddChildPrimitive" is propagated), RenderOcclusionBox(const
//   CMatrix3x4&) 0x00B8D420; CLandscapeBackgroundTreeNode::SetVisibilityFlagAndUpdateParentChain(bool) 0x00BF7370; the engine
//   global 0x01436EA8 (+0x63E occlusion-enabled flag).
// Classes: engine/CLandscapeBackgroundPatch.h, engine/CLandscapeBackgroundTreeNode.h (Map +0xA4), engine/CEngineMap.h (WorldPosX / WorldPosY), engine/CEngineOcclusionManager.h (AllocateOccluderHandle)
//   and engine/CEngineLandscapeRenderer.h (Settings.StaticMapOcclusionEnable +0x63E).
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GETSETTINGS
#define FABLE_RETAIL_CENGINEOCCLUSIONMANAGER_GETRESULT
#define FABLE_RETAIL_CENGINEOCCLUSIONMANAGER_RENDEROCCLUSIONBOX
#define FABLE_RETAIL_CENGINEOCCLUSIONMANAGER_ALLOCATE
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CENGINEMAP_PEEK
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH_RENDER
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_PASS22
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_VISIBILITY
#define FABLE_RETAIL_BACKGROUND_VERTEX_HELPERS_PASS28
#include "fable_compiler.h"
#include "engine/C3DVector.h"
#include "engine/CDataInputStream.h"
#include "engine/CMatrix3x4.h"
#include "engine/C4DVector.h"
#include "engine/CEngineLandscapeRenderer.h"
#include "engine/CEngineOcclusionManager.h"
#include "engine/CLandscapeBackgroundTreeNode.h"
#include "engine/CLandscapeBackgroundPatch.h"
#include "engine/_quarantine/CEngineLandscapeMap.h"
#include "engine/CEngineMap.h"
namespace NEngineInternal {
extern CEngineOcclusionManager* GPOcclusionManager;    // 0x01436E5C
extern CEngineLandscapeRenderer* GPLandscapeRenderer;  // 0x01436EA8
}

void CLandscapeBackgroundPatch::RenderWithOcclusion(long& queryHandle, bool& occluded)
{
    if (NEngineInternal::GPLandscapeRenderer->GetSettings().StaticMapOcclusionEnable) {
        if (queryHandle >= 0) {
            if (NEngineInternal::GPOcclusionManager->GetResult(queryHandle, true) == 0) {
                float y = (float)(Parent->Map->Map->PeekWorldY() + MapY);
                float x = (float)(Parent->Map->Map->PeekWorldX() + MapX);
                CMatrix3x4 box;
                float width = (float)Width;
                float height = (float)Height;
                box.E11 = width; box.E12 = 0.0f;   box.E13 = 0.0f;
                box.E21 = 0.0f;  box.E22 = height; box.E23 = 0.0f;
                box.E31 = 0.0f;  box.E32 = 0.0f;   box.E33 = MaxZ - MinZ;
                box.E41 = x;
                box.E43 = MinZ;
                box.E42 = y;
                queryHandle = NEngineInternal::GPOcclusionManager->RenderOcclusionBox(box);
                if (occluded)
                    Parent->SetVisibilityFlagAndUpdateParentChain(false);
                occluded = true;
            } else {
                NEngineInternal::GPOcclusionManager->StartOcclusionTest();
                Render(true);
                queryHandle = NEngineInternal::GPOcclusionManager->AllocateOccluderHandle();
                occluded = false;
                NEngineInternal::GPOcclusionManager->EndOcclusionTest(queryHandle);
            }
        } else {
            NEngineInternal::GPOcclusionManager->StartOcclusionTest();
            Render(false);
            queryHandle = NEngineInternal::GPOcclusionManager->AllocateOccluderHandle();
            occluded = true;
            NEngineInternal::GPOcclusionManager->EndOcclusionTest(queryHandle);
        }
    } else {
        Render(true);
    }
}
