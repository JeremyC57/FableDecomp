// Leaf: ?FrameStart@CEngineOcclusionManager@@UAEXABVCEngineComponentParams@@@Z
// CEngineOcclusionManager::FrameStart(const CEngineComponentParams&) -- swaps current/previous occlusion vectors, clears current queues, and advances frame; retail 0x00B8DBE0 length 0xE1. Helpers: vector<28>::resize 0x00B8F780 and vector<pair<unsigned long,unsigned long>>::resize 0x009B8350. A member of the shared retail class since 2026-12-23 (slot 1 of vftable 0x012A3CD0; Ego_r.pdb and FableWin.pdb).
#define FABLE_RETAIL_VT_CENGINEOCCLUSIONMANAGER
#define FABLE_RETAIL_CENGINEOCCLUSIONMANAGER_MEMBERS
#define FABLE_RETAIL_CENGINEOCCLUSIONMANAGER_PASS22_FLAREBUFFER
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CPIXELSHADER
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CINDEXBUFFER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#include "engine/CEngineOcclusionManager.h"

void CEngineOcclusionManager::FrameStart(const CEngineComponentParams&)
{
    std::swap(Entries, PrevFrameEntries);
    PrevFrameEntriesSize = EntriesSize;
    EntriesSize = 0;
    FlareTests.swap(PrevFrameFlareTests);
    HandleMapper.swap(PrevFrameHandleMapper);
    ++CurrentFrame;
    FlareTests.resize(0, COccluderFlareEntry());
    HandleMapper.resize(0);
}
