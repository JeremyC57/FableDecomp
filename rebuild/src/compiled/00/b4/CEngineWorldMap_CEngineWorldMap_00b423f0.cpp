// CEngineWorldMap::CEngineWorldMap(const CEngineInit&) -- the engine world map: CEngineComponent base, empty map list / visible list / bank name, the static-map bank file, and defaults (32-unit map offsets, quality clamped to 0..10, minimum-rebuild flag from the settings)
// Leaf: ??0CEngineWorldMap@@QAE@ABVCEngineInit@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B423F0, 223 bytes (+ int3 padding; `ret 4`, returns `this`).
// Label correction: catalogued as "CNavigationLayer::Initialise" (propagated). The vtable stored is 0x012A1F50 = CEngineWorldMap
//   (rtti-vtables.tsv) and the member stores follow Ego_r.pdb CEngineWorldMap.
// Callees: CEngineComponent::CEngineComponent 0x00B59710 (as the landed CEngineCamera ctor 0x00B31700), malloc 0x00BFEA0E (the
//   STLport list header node), CWideString::CWideString() 0x0099AED0, CBankFileAsync::CBankFileAsync 0x009D5F80 (landed) and the
//   empty CBankFileAsync::SetNonCached 0x009D5230 called with true (as the landed CStaticMapBankFile ctor 0x00B3ECC0, vtable 0x012A1EE4).
// Layout (retail; Ego_r.pdb order, STLport 12-byte CArray / 4-byte list, a 0x164-byte bank file): Map +0x0c, MapArrayWidth +0x10,
//   MapArrayHeight +0x14, MapOffsetX +0x18, MapOffsetY +0x1c, MapList +0x20, VisibleMapList +0x2c, StaticMapBankName +0x30,
//   StaticMapFile +0x34, GameWorld +0x198, GameWorldMap +0x19c, StaticMapQuality +0x1a0, EnableMinimumStaticMapRebuild +0x1a4,
//   FirstWorldUpdate +0x1a5, StaticMapOpenState +0x1a8, DynamicUpdateEnabled +0x1ac, BuildRetailStaticMaps +0x1ad,
//   StaticMapBuildStatus +0x1b0, ChangedAreas +0x1b4. The retail class ends there (the PDB's second bank file and header
//   tables are not in this build). The parameter is the shared engine/CEngineInit.h (StaticMapQuality +0x5c, InitFlags +0x60).
// Shape: member objects in declaration order (inline CArray/list/bank-file constructors), the scalars assigned in the body.
extern "C" void* __cdecl malloc(unsigned int size);   // 0x00BFEA0E
#include "engine/CEngineInit.h"                       // CWideString (fable_string.h) with it
#define FABLE_RETAIL_CARRAY
#include "engine/CArray.h"
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_WORLD_LEVEL_WAD_PASS33           // CBankFileAsync() declared
#define FABLE_RETAIL_CBANKFILEASYNC_SETNONCACHED
#define FABLE_RETAIL_CSTATICMAPBANKFILE_CLASS
#define FABLE_RETAIL_CSTATICMAPBANKFILE_CTOR
#include "engine/CBankFileAsync.h"
#include "engine/CStaticMapBankFile.h"                // vtable 0x012A1EE4
CStaticMapBankFile::CStaticMapBankFile() { SetNonCached(true); }          // 0x00B3ECC0; expanded below, as in retail
class CEngineComponentLoadNewSceneParams;
class CEngineComponentParams;
class CEngineComponentRenderParams;
class CEngineComponent { public:                          // vtable 0x012A2544
    virtual ~CEngineComponent();                          // slot 0
    virtual void FrameStart(const CEngineComponentParams&);
    virtual void FrameEnd(const CEngineComponentParams&);
    virtual bool LoadNewScene(const CEngineComponentLoadNewSceneParams&);
    virtual void Render(const CEngineComponentRenderParams&);
    virtual void PreLayerRender(const CEngineComponentRenderParams&);
    virtual void PostLayerRender(const CEngineComponentRenderParams&);
    virtual void WorldFrameUpdate(bool);
    virtual void PausedWorldFrameUpdate();
    virtual CCharString GetConsoleEnableFunctionName();
    virtual unsigned long PeekSceneFilterFlags() const = 0;
    virtual void OnReleaseDefaultPoolResources();
    virtual bool OnRestoreDefaultPoolResources();         // slot 12
    long GlobalPointerAddress;                                      // +0x04
    bool m_enabled;                                // +0x08
    bool KeepAlive;                                      // +0x09
    CEngineComponent();                            // 0x00B59710
};
template <class T> struct _List_node {
    _List_node* _M_next;
    _List_node* _M_prev;
    T           _M_data;
};
template <class T> struct list {                   // STLport list, 4 bytes
    _List_node<T>* _M_node;
    list() : _M_node(0)
    {
        _List_node<T>* node = (_List_node<T>*)malloc(sizeof(_List_node<T>));
        node->_M_next = node;
        node->_M_prev = node;
        _M_node = node;
    }
};
class CEngineMap;
#include "engine/C2DBoxI.h"
class CIDrawWorld;
class CIDrawWorldMap;
class CEngineWorldMap : public CEngineComponent {  // vtable 0x012A1F50
public:
    short*               Map;                      // +0x0c
    long                 MapArrayWidth;            // +0x10
    long                 MapArrayHeight;           // +0x14
    long                 MapOffsetX;               // +0x18
    long                 MapOffsetY;               // +0x1c
    CArray<CEngineMap*>  MapList;                  // +0x20
    list<CEngineMap*>    VisibleMapList;           // +0x2c
    CWideString          StaticMapBankName;        // +0x30
    CStaticMapBankFile   StaticMapFile;            // +0x34
    CIDrawWorld*         GameWorld;                // +0x198
    CIDrawWorldMap*      GameWorldMap;             // +0x19c
    long                 StaticMapQuality;         // +0x1a0
    bool                 EnableMinimumStaticMapRebuild;   // +0x1a4
    bool                 FirstWorldUpdate;         // +0x1a5
    long                 StaticMapOpenState;       // +0x1a8 STATIC_MAP_OPEN_STATE
    bool                 DynamicUpdateEnabled;     // +0x1ac
    bool                 BuildRetailStaticMaps;    // +0x1ad
    long                 StaticMapBuildStatus;     // +0x1b0 STATIC_MAP_BUILD_STATUS
    CArray<C2DBoxI>      ChangedAreas;             // +0x1b4
    CEngineWorldMap(const CEngineInit& init);
    virtual ~CEngineWorldMap();                    // 0x00B42E70, slot 0 with 0x00B44440
    virtual void FrameStart(const CEngineComponentParams&);
    virtual unsigned long PeekSceneFilterFlags() const;
};

CEngineWorldMap::CEngineWorldMap(const CEngineInit& init)
{
    StaticMapQuality = init.StaticMapQuality;
    if (StaticMapQuality < 0)
        StaticMapQuality = 0;
    else if (StaticMapQuality > 10)
        StaticMapQuality = 10;
    MapOffsetX = 32;
    MapOffsetY = 32;
    DynamicUpdateEnabled = false;
    BuildRetailStaticMaps = false;
    MapArrayWidth = 0;
    MapArrayHeight = 0;
    Map = 0;
    GameWorld = 0;
    GameWorldMap = 0;
    EnableMinimumStaticMapRebuild = (init.InitFlags & 2) != 0;
    StaticMapOpenState = 0;
    StaticMapBuildStatus = 0;
    FirstWorldUpdate = true;
}