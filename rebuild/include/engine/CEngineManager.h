#ifndef FABLE_ENGINE_CENGINEMANAGER_H
#define FABLE_ENGINE_CENGINEMANAGER_H
// New shared header (chunk 1013b, row 0x00507650 CWorldMap::LoadWorldFromBinaryFile): the game's engine manager singleton.
// Layout: Ego_r.pdb CEngineManager { vptr; list<CIEngine*> Engines; vector<C2DBoxI> ChangedAreas } with retail STLport sizes
// (list 4, vector 0xC): sizeof 0x14 (retail `push 14h ; call new` before the inline constructor, 0x005078AF / 0x00436FBD),
// vtable 0x01231584. The landed member rows (AddMap 0x006403A0, AddChangedArea 0x00640560, AddEngine 0x006404D0, ...) model
// the same offsets locally (Engines sentinel +4, ChangedAreas +8).
// Constructor: inline in retail (0x005078BF: the vtable store, STLport _List_base's `_M_node = 0 ; allocate(1)` sentinel with
// next / prev to itself, the three zero vector words +8 / +0xC / +0x10); no out-of-line ??0CEngineManager in either PDB.
// Member names: Ego_r.pdb ?AddMap@CEngineManager@@QAEXJ@Z, ?AddChangedArea@CEngineManager@@QAEXABVC2DBoxI@@@Z, ...
#include "rebuild_abi.h"
#include "engine/CTBaseSingleton.h"
#include "engine/C2DBoxI.h"
#include "stlport/fable_containers.h"
class CIEngine;
class CEngineManager : public CTBaseSingleton<CEngineManager> {
public:
    CEngineManager() { }
    virtual ~CEngineManager();
    void AddEngine(CIEngine& engine);                       // 0x006404D0
#ifdef FABLE_RETAIL_CENGINEMANAGER_REMOVEENGINE
    // Opt-in (row 0x006404B0): Ego_r.pdb + FableWin.pdb ?RemoveEngine@CEngineManager@@QAEXAAVCIEngine@@@Z. Declaration only, no layout change.
    void RemoveEngine(CIEngine& engine);                    // 0x006404B0
#endif
#ifdef FABLE_RETAIL_CENGINEMANAGER_CLEANUP
    // Retail opt-in (chunk H40g, row 0x00507C30; re-based by agent wfE10): Ego_r.pdb ?Cleanup@CEngineManager@@QAEXXZ (Ego_r 0x005A5930,
    // right before AddEngine 0x005A5950; retail 0x00640490 right before AddEngine 0x006404D0), the call after DeleteAllLevels /
    // DeleteAllRegions (0x00507C93). Declaration only.
    void Cleanup();
#endif
#ifdef FABLE_RETAIL_VISITED_CENGINEMANAGER_PASS32
    // Ego_r 005A58D0 and FableWin 01E8E940. Retail 00640430.
    void SetMapAsUnloaded(long map);
#endif
    void AddMap(long map);                                  // 0x006403A0
    void AddChangedArea(const C2DBoxI& area);               // 0x00640560
#ifdef FABLE_RETAIL_CENGINEMANAGER_ONRENDER
    // Opt-in (wfA2, row 0x00435530 CDisplayEngine::DoRender): Ego_r.pdb ?OnRender@CEngineManager@@QAEXXZ, out of line in retail at
    // 0x00640500 (DoRender 0x004356EA, ecx = CTBaseSingleton<CEngineManager>::Get()). Declaration only.
    void OnRender();                                        // 0x00640500
#endif
private:
    std::list<CIEngine*> Engines;                           // +0x04
    std::vector<C2DBoxI> ChangedAreas;                      // +0x08
};
FABLE_STATIC_ASSERT_AT(27, sizeof(CEngineManager) == 0x14);
#endif
