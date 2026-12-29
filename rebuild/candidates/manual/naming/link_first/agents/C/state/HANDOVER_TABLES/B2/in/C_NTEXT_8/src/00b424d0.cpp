// CEngineWorldMap::FrameStart(const CEngineComponentParams& params) -- per-frame start: auto-build the world map grid, walk the map list from index 1 (a loop whose body compiled away), discard the pending changed-area list and let the static map bank file process its disposal list, then clear FirstWorldUpdate
// Leaf: ?FrameStart@CEngineWorldMap@@UAEXABVCEngineComponentParams@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B424D0, length 86 bytes (the oracle row carries 10 bytes of int3 padding).
// Callees: CEngineWorldMap::AutoBuildWorldMapGrid @ 0x00B40070, the 16-byte-element vector erase(first, last) @ 0x00515BC0 (manifest
// "Vector_RemoveAt", also used by CEngineManager::OnRender) on ChangedAreas, CBankFileAsync::ProcessDisposalList @ 0x009D6730 on StaticMapFile.
// Shape: the empty loop survives because its bound re-reads MapList's size each iteration (`(end - begin) >> 2`, unsigned compare); the
// erase arguments are read last-first (`mov edx,[+1B8h] ; mov eax,[+1B4h]`). Retail offsets differ from engine/CEngineWorldMap.h (Ego PDB):
// the retail CArray is 12 bytes and the list 4, so MapList +0x20 is followed by StaticMapFile at +0x34, ChangedAreas at +0x1b4 and
// FirstWorldUpdate at +0x1a5 (PDB +0x234 / +0x225). The header declares neither FrameStart nor ChangedAreas with its type, so the class stands here.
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
#include "engine/CArray.h"

class CEngineWorldMap { public:
    unsigned char             _pad0[0x1c];        // +0x04 (after the vptr)
    CArray<CEngineMap*>       MapList;             // +0x20
    unsigned char             _pad1[0x34 - 0x2c];
    CStaticMapBankFile        StaticMapFile;       // +0x34
    unsigned char             _pad2[0x1a5 - 0x34 - sizeof(CStaticMapBankFile)];
    bool                      FirstWorldUpdate;    // +0x1a5
    unsigned char             _pad3[0x1b4 - 0x1a6];
    std::vector<C2DBoxI>      ChangedAreas;        // +0x1b4
    virtual void FrameStart(const CEngineComponentParams& params);
    CEngineWorldMap();
private:
    void AutoBuildWorldMapGrid();   // 0x00B40070
};

void CEngineWorldMap::FrameStart(const CEngineComponentParams& params)
{
    AutoBuildWorldMapGrid();
    for (unsigned long i = 1; i < MapList.size(); ++i) {
    }
    ChangedAreas.erase(ChangedAreas.begin(), ChangedAreas.end());
    StaticMapFile.ProcessDisposalList();
    FirstWorldUpdate = false;
}
