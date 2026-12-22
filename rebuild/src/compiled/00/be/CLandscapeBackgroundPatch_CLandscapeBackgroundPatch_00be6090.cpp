// CLandscapeBackgroundPatch::~CLandscapeBackgroundPatch() -- dispose owned resources, unregister and destroy edge strips.
// Leaf: ??1CLandscapeBackgroundPatch@@UAE@XZ
// Native0x00be6090 length284; VT012a803c slots0..8 independently mapped; edge ctor00bfc370.
// NF265 (2026-11-22): the renderer global, its memory manager and their four calls are the shared classes now (two sources each):
//   0x01436EA8 ?GPLandscapeRenderer@NEngineInternal@@3PAVCEngineLandscapeRenderer@@A (nf256 / nf260 proof; was the Native renderer stand-in);
//   MemoryManager +0x6B0 is the retail CEngineLandscapeMemoryManager, whose public DeleteIndexBuffer 0x00BDA090 / DeleteVertexBuffer
//   0x00BDA0D0 / DeleteTexture 0x00BDA110 (Ego_r.pdb + FableWin.pdb; retail order IB / VB / Tex = the PDBs' public order) were the
//   Native::LandscapeMemory stand-ins; UnregisterSubPatchForZSorting 0x00B677A0 = ?UnregisterSubPatchForZSorting@CEngineLandscapeRenderer@@QAEXAAJ@Z
//   (Ego_r.pdb + FableWin.pdb; was Native::Renderer). The overlaid headers come first (declaration-only opt-ins).
// Naming (2026-12-22, kit B_DELDTOR_1): the class is the shared CLandscapeBackgroundPatch (??1CLandscapeBackgroundPatch@@UAE@XZ, Ego_r.pdb + FableWin.pdb; the landed
//   deleting destructor 0x00BE8E60 calls it by that name) on CLandscapeBackgroundSubNodeBase and CMovableResource, with CPatchTesselationEdgeStrip members; was the made-up
//   Native::Patch / SubNodeBase / Movable / EdgeStrip / Water.
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_DELETEINDEXBUFFER
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_DELETEVERTEXBUFFER
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_DELETETEXTURE
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_UNREGISTERSUBPATCHFORZSORTING
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_SLOTS_5_TO_8
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH_VIRTUALS
#define FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_DTOR
#define FABLE_RETAIL_WATER_OCCLUSION_ORIGINAL_CHAIN_PASS22
#define FABLE_RETAIL_CENGINEWATERBACKGROUNDSUBPATCH_VIRTUALS
#include "engine/CEngineLandscapeMemoryManager.h"
#include "engine/CEngineLandscapeRenderer.h"
#include "engine/CMovableResource.h"
#include "engine/CEngineWaterBackgroundSubPatch.h"
#include "engine/CLandscapeBackgroundPatch.h"
CLandscapeBackgroundPatch::~CLandscapeBackgroundPatch() {
 for(int i=0;i<4;++i){
  if(BridgeVertexBuffers[i]){NEngineInternal::GPLandscapeRenderer->MemoryManager->DeleteVertexBuffer(BridgeVertexBuffers[i]);BridgeVertexBuffers[i]=0;}
  if(BridgeIndexBuffers[i]){NEngineInternal::GPLandscapeRenderer->MemoryManager->DeleteIndexBuffer(BridgeIndexBuffers[i]);BridgeIndexBuffers[i]=0;}
 }
 if(Texture){NEngineInternal::GPLandscapeRenderer->MemoryManager->DeleteTexture(Texture);Texture=0;}
 if(!SharedIndexBuffer && IndexBuffer){NEngineInternal::GPLandscapeRenderer->MemoryManager->DeleteIndexBuffer(IndexBuffer);IndexBuffer=0;}
 if(WaterSubPatch){delete WaterSubPatch;WaterSubPatch=0;}
 if(VertexBuffer){NEngineInternal::GPLandscapeRenderer->MemoryManager->DeleteVertexBuffer(VertexBuffer);VertexBuffer=0;}
 if(ZSorterHandle>=0)NEngineInternal::GPLandscapeRenderer->UnregisterSubPatchForZSorting(ZSorterHandle);
}