// NF131 (2026-11-20, q6182): the row now uses the candidates header opt-ins below (one-argument const GetBlockData, the PDB stream ctor).
#define FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_GETBLOCKDATA
#define FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_ISBLOCKLOADED_CONST
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM_LOD_CTOR
// NF188 (2026-11-20, q4251): the row's stream is the shared engine/CMemoryDataInputStream.h class (LOD_SHARED opt-in); its implicit
//   destructor calls ~CDataStream, so the test stubs the stream classes' out-of-line members instead of a local destructor.
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM_LOD_SHARED
// wfh1 (F568-6, 2026-12-01): the row's block manager and tree node are the engine headers' classes (LOD_ENGINE_CLASSES opt-in). The
//   test stubs their out-of-line members in the PDB spellings and keeps both objects in static storage (the engine manager owns a
//   map; the engine tree node is polymorphic, so its stub constructor also needs the base and override virtuals defined).
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_LOD_ENGINE_CLASSES
#include <new>
#include <stdio.h>
#include <string.h>
#include "candidates/landscape_background_lod_compiled.h"
#include "fable_string.h"
#include <stdlib.h>

static int g_addRequests, g_finished, g_constructed, g_defaults, g_headers, g_updates, g_releases;
static bool g_loaded;
static LS_LOADING_STATUS g_updateStatus;
static unsigned long g_width, g_height;
static unsigned char g_blockData[8];
static double g_managerStorage[4];
static double g_nodeStorage[0xE8 / 8];

static CMovableResource* g_nodeOwner;
static CEngineLandscapeMap* g_map;
static int g_notActive;                                                     // updates that ran while the map did not say so
void* __fastcall CLandscapeBackgroundTreeNode::operator new(unsigned int bytes, CMovableResource* owner)
{
    g_nodeOwner = owner;
    return ::operator new(bytes);
}
void __fastcall CLandscapeBackgroundTreeNode::operator delete(void*, CMovableResource*) { abort(); }

void CEngineStaticMapFileBlockManager::AddRequest(long, long, bool) { ++g_addRequests; }
bool CEngineStaticMapFileBlockManager::IsBlockLoaded(long) const { return g_loaded; }
const unsigned char* CEngineStaticMapFileBlockManager::GetBlockData(long) const { return g_blockData; }
void CEngineStaticMapFileBlockManager::DeleteUnusedBlocks() { ++g_finished; }
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CDataStream::~CDataStream() {}
CDataInputStream::CDataInputStream() {}
void CDataInputStream::Close() { abort(); }
void CDataInputStream::SetPosition(unsigned long) { abort(); }
void CDataInputStream::ReadCompressed(void*, long) { abort(); }
void CDataInputStream::ReadZlibCompressed(void*, long) { abort(); }
CCharString CDataInputStream::ReadNullTerminatedString() { abort(); return CCharString(); }
CWideString CDataInputStream::ReadNullTerminatedWString() { abort(); return CWideString(); }
void CDataInputStream::InternalReadNextSourceChunk(const unsigned char*&, long&) { abort(); }
bool CDataInputStream::NeedsBufferedRead(long) { abort(); return false; }
void CDataInputStream::InternalReadUnbuffered(unsigned char*, long) { abort(); }
void CMemoryDataInputStream::ReadCompressed(void*, long) { abort(); }
CCharString CMemoryDataInputStream::ReadNullTerminatedString() { abort(); return CCharString(); }
CWideString CMemoryDataInputStream::ReadNullTerminatedWString() { abort(); return CWideString(); }
CMemoryDataInputStream::CMemoryDataInputStream(const void*, unsigned long) {}
CLandscapeBackgroundTreeNode::CLandscapeBackgroundTreeNode(CEngineLandscapeMap*, CLandscapeBackgroundTreeNode*, long) { ++g_constructed; }
void CLandscapeBackgroundTreeNode::RelocateData(long, void*, void*, long) { abort(); }
bool CLandscapeBackgroundTreeNode::FreeableResourceFreeBlock() { abort(); return false; }
bool CMovableResource::CanRelocateData(long) const { abort(); return false; }
unsigned long CMovableResource::Verify() const { abort(); return 0; }
void CLandscapeBackgroundTreeNode::BuildDefaultSection(long, long, long width, long height)
{ ++g_defaults; g_width = width; g_height = height; }
void CLandscapeBackgroundTreeNode::LoadHeader(CDataInputStream&) { ++g_headers; }
LS_LOADING_STATUS CLandscapeBackgroundTreeNode::UpdateStaticLOD(double, bool, CEngineStaticMapFileBlockManager*)
{ ++g_updates; if (!g_map->LandscapeUpdateActive) ++g_notActive; return g_updateStatus; }
void CEngineLandscapeMap::ReleaseFileBlockLoad() { ++g_releases; }

static void Reset()
{
    g_addRequests = g_finished = g_constructed = g_defaults = g_headers = g_updates = g_releases = 0;
    g_loaded = false;
    g_nodeOwner = 0;
    g_updateStatus = LS_LOADING_READY;
    g_width = g_height = 0;
}

int main()
{
    static double mapStorage[(sizeof(CEngineLandscapeMap) + 7) / 8];         // the class is abstract: its members are all this function reads
    CEngineLandscapeMap& map = *reinterpret_cast<CEngineLandscapeMap*>(mapStorage);
    g_map = &map;
    CEngineMap owner;
    CEngineStaticMapFileBlockManager& manager = *reinterpret_cast<CEngineStaticMapFileBlockManager*>(g_managerStorage);
    CLandscapeGPUUpdateQueue queue;
    CLandscapeBackgroundTreeNode* existing = ::new(g_nodeStorage) CLandscapeBackgroundTreeNode(&map, 0, 0);

    Reset(); memset(&map, 0, sizeof(map));
    map.StaticMapFileBlockManager = &manager;
    map.BackgroundTree = existing;
    g_updateStatus = LS_LOADING_PENDING;
    if (map.UpdateBackgroundLOD(queue, 4.0, true) != LS_LOADING_PENDING) return 1;
    if (g_updates != 1 || g_finished != 1 || map.LandscapeUpdateActive) return 2;

    Reset(); memset(&map, 0, sizeof(map)); memset(&owner, 0, sizeof(owner));
    map.OwnerMap = &owner; map.StaticMapFileBlockManager = &manager;
    map.BackgroundLoadEntry = &map; map.BackgroundHeaderBlockId = 7; map.BackgroundHeaderBlockSize = 8;
    if (map.UpdateBackgroundLOD(queue, 1.0, false) != LS_LOADING_PENDING) return 3;
    if (g_addRequests != 1 || !map.BackgroundHeaderRequestIssued || g_finished != 1) return 4;

    Reset(); memset(&map, 0, sizeof(map)); memset(&owner, 0, sizeof(owner));
    owner.BackgroundWidth = 12; owner.BackgroundHeight = 34;
    map.OwnerMap = &owner; map.StaticMapFileBlockManager = &manager;
    if (map.UpdateBackgroundLOD(queue, 2.0, false) != LS_LOADING_READY) return 5;
    if (g_nodeOwner != &map || g_constructed != 1 || g_defaults != 1 || g_width != 12 || g_height != 34 || g_updates != 1) return 6;

    Reset(); memset(&map, 0, sizeof(map)); memset(&owner, 0, sizeof(owner));
    map.OwnerMap = &owner; map.StaticMapFileBlockManager = &manager;
    map.BackgroundLoadEntry = &map; map.BackgroundHeaderBlockId = 9; map.BackgroundHeaderBlockSize = 8;
    g_loaded = true;
    if (map.UpdateBackgroundLOD(queue, 3.0, false) != LS_LOADING_READY) return 7;
    if (g_nodeOwner != &map || g_constructed != 1 || g_headers != 1 || g_releases != 1 || g_updates != 1) return 8;
    if (g_notActive || map.LandscapeUpdateActive) return 9;
    printf("LANDSCAPE_BACKGROUND_LOD_TEST PASS\n");
    return 0;
}
