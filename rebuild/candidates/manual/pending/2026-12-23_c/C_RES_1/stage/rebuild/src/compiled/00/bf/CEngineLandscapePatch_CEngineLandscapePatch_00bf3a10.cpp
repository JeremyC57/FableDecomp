// CEngineLandscapePatch::CEngineLandscapePatch() -- default constructor: vtable, empty LoadingPatch counted pointer, the foreground flag bits (only ForegroundNeeded set), and null layer meshes / water patch / file span / fast-access texture ids
// Leaf: ??0CEngineLandscapePatch@@QAE@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF3A10, 48 bytes. Ego_r.pdb: ??0CEngineLandscapePatch@@QAE@XZ (the manifest label
// "NHeroInformationScreens_Initialize" is propagated). Vtables: 0x012A8200 = CEngineLandscapePatch (rtti-vtables.tsv; its slots
// 0x00BDD3E0 / 0x00BF3980 RelocateData / 0x00BF3840 CanRelocateData), the CMovableResource base store is dead and dropped.
// Layout (Ego_r.pdb CEngineLandscapePatch, 0x48 bytes): Map +4 (left uninitialised), LayerMeshList +8, FastAccessTextureIDs +0xc,
// FastAccessTextureIDCount +0x10 (word), WaterPatch +0x14, FilePos +0x18, FileDataSize +0x1c, BoundingBox +0x20 (no constructor
// code), MapX/MapY +0x38/+0x3a, the five `bool:1` flags in the byte at +0x3c, LoadingPatch CCountedPointer<CBankFileAsyncData> +0x40.
// Shape: the member counted pointer's inline constructor zeroes both words right after the vtable store; the body then writes
// LayerMeshList, the flag byte as one read-modify-write (`and dl,0F0h ; or dl,10h`: four flags cleared, ForegroundNeeded set;
// the LayerMeshList store is scheduled between its load and store) and the remaining members in the body's order (WaterPatch,
// FilePos, FileDataSize, FastAccessTextureIDs, the count) from one zero register. Grades: 2 (flags-first body put +8 after the byte store).
class CBankFileAsyncData;
class CEngineLandscapeMap;
class CLandscapeLayerMesh;
class CWaterPatchMesh;

#include "fable_compiler.h"
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA      // with the next line: ~CCountedPointer is expanded in the deleting destructor, as in retail
#define FABLE_RETAIL_SPEECH_EXIT_PASS33
#include "engine/CCountedPointer.h"

class C3DBoundingBox { public:
    float m_min[3];
    float m_max[3];
};

#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#include "engine/CEngineLandscapeMemoryManager.h"
#include "fable_compiler.h"
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER   // NEngineInternal::GPLandscapeRenderer, 0x01436EA8
#include "engine/CEngineLandscapeRenderer.h"        // MemoryManager +0x6b0

class CEngineLandscapePatch : public CMovableResource {
public:
    CEngineLandscapeMap*  Map;                     // +0x04
    CLandscapeLayerMesh*  LayerMeshList;           // +0x08
    unsigned short*       FastAccessTextureIDs;    // +0x0c
    unsigned short        FastAccessTextureIDCount;// +0x10
    CWaterPatchMesh*      WaterPatch;              // +0x14
    long                  FilePos;                 // +0x18
    long                  FileDataSize;            // +0x1c
    C3DBoundingBox        BoundingBox;             // +0x20
    unsigned short        MapX;                    // +0x38
    unsigned short        MapY;                    // +0x3a
    bool                  TexturesLoaded : 1;      // +0x3c
    bool                  HasForegroundVB : 1;
    bool                  ForegroundCanDraw : 1;
    bool                  InForegroundRange : 1;
    bool                  ForegroundNeeded : 1;
    CCountedPointer<CBankFileAsyncData> LoadingPatch;   // +0x40
    CEngineLandscapePatch();
    void Clear();                                  // 0x00BF38F0
    virtual ~CEngineLandscapePatch();              // 0x00BF3A40, defined below
    static void operator delete(void* block) { NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(block); }
private:
    virtual void RelocateData(long, void*, void*, long);
    virtual bool CanRelocateData(long) const;
public:
    
};

CEngineLandscapePatch::CEngineLandscapePatch()
{
    LayerMeshList = 0;
    TexturesLoaded = false;
    HasForegroundVB = false;
    ForegroundCanDraw = false;
    InForegroundRange = false;
    ForegroundNeeded = true;
    WaterPatch = 0;
    FilePos = 0;
    FileDataSize = 0;
    FastAccessTextureIDs = 0;
    FastAccessTextureIDCount = 0;
}

CEngineLandscapePatch::~CEngineLandscapePatch()            // 0x00BF3A40; expanded in the deleting destructor 0x00BF5D30, as in retail
{
    Clear();
}
