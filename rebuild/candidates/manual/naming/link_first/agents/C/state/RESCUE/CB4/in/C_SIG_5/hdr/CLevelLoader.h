#ifndef FABLE_ENGINE_CLEVELLOADER_H
#define FABLE_ENGINE_CLEVELLOADER_H
#ifdef FABLE_RETAIL_CLEVELLOADER
// Retail opt-in (2026-11-03, chunk 719 row 0x00501150 CWorldMap::LoadLevelFromFiles): the polymorphic retail class.
// Base: Ego_r.pdb CLevelLoader members start at +0x14 after the CSuspendableProcessMicrothread base (0x14 bytes); the loop in
// 0x00501150 calls vtable slot 1 (RunSuspendableProcess) on it. Nested CObject / CObject::CLevelFiles: Ego_r.pdb member names
// at retail STLport sizes (set 0xc, vector 0xc): CObject 0x20 (LoadableSections +0x0, PLevelLoader +0xc, RegionLevelFiles
// +0x10, RegionIndex +0x1c; the inline default ctor zeroes PLevelLoader and builds the two containers, RegionIndex is left),
// CLevelFiles 0x1c (LevelID, PTopologyFile, PNavigationFile, PThingFile; ??1CLevelFiles 0x0050F980 out of line, the default
// ctor inline and leaving LevelID). Methods: Ego_r.pdb / Fable.exe bindings (SetAsLoading 0x006C27A0, Add 0x006C2120,
// IsBusy 0x006C20A0).
#include "engine/CSuspendableProcessMicrothread.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
class CAFile; class CThingManager; class CWorld; class CWorldMap;
class CLevelLoader : public CSuspendableProcessMicrothread {
public:
    class CObject {
    public:
        class CLevelFiles {
        public:
#ifdef FABLE_RETAIL_CLEVELFILES_IMPLICIT
            // Nested opt-in (B12A, row 0x00500540 CWorldMap::LoadRegion; first found by hand850): Ego_r.pdb and FableWin.pdb mark the
            // CLevelFiles ctor / dtor compiler-generated (0x103), so the destructor is left implicit. VC7.1 still calls it out of line
            // (0x0050F980) and the default ctor's zero stores then reach the push_back copy (retail 0x00500B08: the copy stores the
            // known nulls, no AddRef test).
#else
            ~CLevelFiles();                                              // 0x0050F980
#endif
            long                    LevelID;                             // +0x00
            CCountedPointer<CAFile> PTopologyFile;                       // +0x04
            CCountedPointer<CAFile> PNavigationFile;                     // +0x0c
            CCountedPointer<CAFile> PThingFile;                          // +0x14
        };
        CObject() : PLevelLoader(0) { }
#ifdef FABLE_RETAIL_STLP_NAMES_DTOR
        ~CObject();
#endif
        void SetAsLoading(const std::vector<CLevelFiles>& levelFiles, const std::set<CCharString>& loadableSections, long regionIndex);   // 0x006C27A0
#ifdef FABLE_RETAIL_CLEVELLOADER_OBJECT_ONADD
        // Nested opt-in (N1_IDC, row 0x006C20B0): Ego_r.pdb / FableWin.pdb ?OnAdd@CObject@CLevelLoader@@QAEXABV2@@Z (public).
        // Declaration only: no layout change.
        void OnAdd(const CLevelLoader& loader);                          // 0x006C20B0
#endif
    private:
#ifdef FABLE_RETAIL_LEVEL_LOADER_OBJECT_LOAD_PASS29
        void Load(CASuspendableProcess& suspendable_process);
#endif
#ifdef FABLE_RETAIL_CLEVELLOADER_OBJECT_FRIEND
        // Nested opt-in (row 0x006C2710): retail's CLevelLoader queue step calls CObject::Load 0x006C2170, which both PDBs have private
        // (?Load@CObject@CLevelLoader@@AAEXAAVCASuspendableProcess@@@Z). Access only: no layout change.
        friend class CLevelLoader;
#endif
        std::set<CCharString>    LoadableSections;                      // +0x00
        CLevelLoader*            PLevelLoader;                          // +0x0c
        std::vector<CLevelFiles> RegionLevelFiles;                      // +0x10
        long                     RegionIndex;                           // +0x1c
    };
#ifdef FABLE_RETAIL_CLEVELLOADER_CTOR_PASS23
    // Retail opt-in (Codex pass23): both original PDBs original three-reference constructor.
    CLevelLoader(CThingManager&,CWorldMap&,CWorld&);
#endif
    bool IsBusy() const;                                                 // 0x006C20A0
#ifdef FABLE_RETAIL_CLEVELLOADER_SUSPENDABLEPROCESS
    // Opt-in (PLAN5 agent A, E3, row 0x006C27D0): the override of CASuspendableProcess's slot 4, Ego_r.pdb + FableWin.pdb
    // ?SuspendableProcess@CLevelLoader@@MAEXXZ (protected virtual; retail RTTI vftable of CLevelLoader), which tail-jumps to the queue step
    // 0x006C2710 (descriptive name ProcessHoverAnimQueue, rebuild/oracles/descriptive_names.tsv). Declarations only; no layout change, no new slot.
    void ProcessHoverAnimQueue();                                        // 0x006C2710
protected:
    virtual void SuspendableProcess();                                   // slot 4  0x006C27D0
public:
#endif
#ifdef FABLE_RETAIL_CLEVELLOADER_LOADALL
    // Nested opt-in (chunk 846, row 0x00520D00 CThingManager::LoadEntitiesFromScript): the "load every section" selector. Both PDB
    // name sets carry `dynamic initializer for 'CLevelLoader::LoadAllSectionName'` (a static CCharString member; "XXX_ALL" at
    // 0x013BAB08) and Ego_r.pdb ?GetLoadAllSectionName@CLevelLoader@@SI?AVCCharString@@XZ, inline in retail (a by-value copy:
    // `push 013BAB08h ; call CCharString(const CCharString&) 0x0099EC30` at 0x00520E43). Public static per the Codex pass 12 TPI
    // extraction. Declarations only: no layout change.
    static CCharString LoadAllSectionName;                               // 0x013BAB08
    static CCharString __fastcall GetLoadAllSectionName() { return LoadAllSectionName; }
#endif
#ifdef FABLE_RETAIL_CLEVELLOADER_GLOBALSECTION
    // agentFAM09 opt-in (row 0x0121E160, its dynamic initializer): both PDB name sets carry `dynamic initializer for
    // 'CLevelLoader::GlobalSectionName'' right after LoadAllSectionName ("NULL" at 0x013BAB0C) and Ego_r.pdb
    // ?GetGlobalSectionName@CLevelLoader@@SI?AVCCharString@@XZ; public static per Anniv360 Test PDB (third source)
    // ?GlobalSectionName@CLevelLoader@@2VCCharString@@A. Declaration only: no layout change.
    static CCharString GlobalSectionName;                                // 0x013BAB0C
#ifdef FABLE_RETAIL_CLEVELLOADER_GETGLOBALSECTION
    // Nested opt-in (agentNF26, 2026-11-12, row 0x004CA010 CThing::ConstructFromParams): Ego_r.pdb ?GetGlobalSectionName@CLevelLoader@@SI?AVCCharString@@XZ,
    // inline in retail (a by-value copy of GlobalSectionName through CCharString(const CCharString&) 0x0099EC30).
    static CCharString __fastcall GetGlobalSectionName() { return GlobalSectionName; }
#endif
#endif
#ifdef FABLE_RETAIL_CLEVELLOADER_CTOR
    // Retail opt-in (chunk H40g, row 0x00507C30; re-based by agent wfE10): Ego_r.pdb ??0CLevelLoader@@QAE@AAVCThingManager@@AAVCWorldMap@@AAVCWorld@@@Z,
    // out of line (retail 0x006C26B0, called after operator new(0x24) at 0x00507C6D; next to Add 0x006C2120 as in Ego_r).
    CLevelLoader(CThingManager& thingManager, CWorldMap& worldMap, CWorld& world);
#endif
    void Add(const CCountedPointer<CObject>& object);                    // 0x006C2120
private:
    std::list<CCountedPointer<CObject> > ObjectList;                     // +0x14
    CThingManager*                       ThingManager;                   // +0x18
    CWorldMap*                           WorldMap;                       // +0x1c
    CWorld*                              World;                          // +0x20
};
FABLE_STATIC_ASSERT_AT(67, sizeof(CLevelLoader) == 0x24);
FABLE_STATIC_ASSERT_AT(68, sizeof(CLevelLoader::CObject) == 0x20);
FABLE_STATIC_ASSERT_AT(69, sizeof(CLevelLoader::CObject::CLevelFiles) == 0x1c);
#else // flattened Ego_r layout (the landed default)
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CLevelLoader = 0x2c.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CLevelLoader = 0x24.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

class CThingManager;
class CWorld;
class CWorldMap;

#pragma pack(push, 1)
class CLevelLoader {
public:
    void*          __vftable;                                // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char  _pad_0x04[0x4];                           // +0x04
    unsigned char  _pad_0x08[0x4];                           // +0x08
    unsigned char  _pad_0x0c[0x4];                           // +0x0c
    unsigned char  _pad_0x10[0x4];                           // +0x10
    unsigned char  ObjectList[0x4];                          // +0x14 list<CCountedPointer<CLevelLoader::CObject>,std::allocator<CCountedPointer<CLevelLoader::CObject>_>_>
    CThingManager* ThingManager;                             // +0x18
    CWorldMap*     WorldMap;                                 // +0x1c
    CWorld*        World;                                    // +0x20
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(99, sizeof(CLevelLoader) == 0x24);
FABLE_STATIC_ASSERT_AT(100, offsetof(CLevelLoader, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(101, offsetof(CLevelLoader, ObjectList) == 0x14);
FABLE_STATIC_ASSERT_AT(102, offsetof(CLevelLoader, ThingManager) == 0x18);
FABLE_STATIC_ASSERT_AT(103, offsetof(CLevelLoader, WorldMap) == 0x1c);
FABLE_STATIC_ASSERT_AT(104, offsetof(CLevelLoader, World) == 0x20);

#endif // FABLE_RETAIL_CLEVELLOADER

#endif // FABLE_ENGINE_CLEVELLOADER_H
