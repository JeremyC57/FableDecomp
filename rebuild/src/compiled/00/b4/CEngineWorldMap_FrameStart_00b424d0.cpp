// CEngineWorldMap::FrameStart(const CEngineComponentParams& params) -- per-frame start: auto-build the world map grid, walk the map list from index 1 (a loop whose body compiled away), discard the pending changed-area list and let the static map bank file process its disposal list, then clear FirstWorldUpdate
// Leaf: ?FrameStart@CEngineWorldMap@@UAEXABVCEngineComponentParams@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B424D0, length 86 bytes (the oracle row carries 10 bytes of int3 padding).
// Callees: CEngineWorldMap::AutoBuildWorldMapGrid @ 0x00B40070, the 16-byte-element vector erase(first, last) @ 0x00515BC0 (manifest
// "Vector_RemoveAt", also used by CEngineManager::OnRender) on ChangedAreas, CBankFileAsync::ProcessDisposalList @ 0x009D6730 on StaticMapFile.
// Shape: the empty loop survives because its bound re-reads MapList's size each iteration (`(end - begin) >> 2`, unsigned compare); the
// erase arguments are read last-first (`mov edx,[+1B8h] ; mov eax,[+1B4h]`). Retail offsets differ from the Ego PDB:
// the retail CArray is 12 bytes and the list 4, so MapList +0x20 is followed by StaticMapFile at +0x34, ChangedAreas at +0x1b4 and
// FirstWorldUpdate at +0x1a5 (PDB +0x234 / +0x225).
class CEngineComponentParams;
class CEngineMap;

#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE   // vector<C2DBoxI>::erase(first, last) 0x00515BC0
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILEASYNC_DATA
#define FABLE_RETAIL_CBANKFILEASYNC_UPDATEPENDING_BODY
#include "engine/CBankFileAsyncData.h"
#include "engine/CBankFileAsync.h"
#define FABLE_RETAIL_CSTATICMAPBANKFILE_CLASS
#include "engine/CStaticMapBankFile.h"
#include "stlport/fable_containers.h"
#include "engine/C2DBoxI.h"

#define FABLE_RETAIL_CENGINEWORLDMAP
#define FABLE_RETAIL_CENGINEWORLDMAP_GAMEWORLD
#define FABLE_RETAIL_CENGINEWORLDMAP_STATICMAPFILE
#define FABLE_RETAIL_CENGINEWORLDMAP_FRAMESTART
#include "engine/CEngineWorldMap.h"

void CEngineWorldMap::FrameStart(const CEngineComponentParams& params)
{
    AutoBuildWorldMapGrid();
    for (unsigned long i = 1; i < MapList.size(); ++i) {
    }
    ChangedAreas.erase(ChangedAreas.begin(), ChangedAreas.end());
    StaticMapFile.ProcessDisposalList();
    FirstWorldUpdate = false;
}
