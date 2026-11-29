// Leaf: ?ProcessButtonAReleased@CTCInventoryMap@@UAEXXZ
// CTCInventoryMap::ProcessButtonAReleased() -- A released on the map screen: in selection state 1 with the world map active and a region chosen, leaves the world map (drops the map primitives, starts the mini-map file loading for the region, rebuilds the quest and teleport markers and re-selects); in state 0 with teleporting allowed and the screen not opened from the hero-information screens, teleports to the active region; otherwise the base handler
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00602F30, length 208 bytes (+ int3 padding); speed TU (no frame pointer).
// Callees: CTCInventoryMap's map-primitive release @ 0x005FC510 (manifest "ComboBox_ClearAllLists" is propagated; it clears the three
// MapScreen*PrimitiveHandles vectors), CTCBase::PeekWorld() const @ 0x00686A80 (manifest "CViewBase::GetDisplayEngine"), CWorld virtual slot
// 13 (+0x34, PeekWorldMap), CWorldMap::GetRegion(long) @ 0x004FC180 (CRegion&), CPlayerGui::GetPMiniMapDisplay() @ 0x00437CE0 on (&CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get())
// (0x013B8790), CMiniMapDisplay::InitialiseMiniMapFileLoading_Region(const CRegion&, const CCharString&, bool) @ 0x00829D90 with CWorld::CurrentWorldName
// (+0x84), CTCInventoryMap::FindQuestsForActiveRegion @ 0x005FD0F0 and FindTeleportsForActiveRegion @ 0x005FD1D0, CTCInventoryBase virtual
// slot 46 (+0xB8, the selection hook taking 0), the NHeroInformationScreens::CBase secondary base's virtual slot 3 (+0x130),
// CTCInventoryMap::TeleportToActiveRegion @ 0x005FBFA0 and CTCInventoryBase::ProcessButtonAReleased @ 0x005BC65C (both tail-jumped).
// Layout: CTCInventoryBase InventorySelectionState +0x1C; retail WorldMapActive +0x234 and ActiveRegionIndex +0x238 (PDB +0x290/+0x294);
// CWorld teleport-allowed byte +0xD5 (named from use, as the landed IsTeleportValid 0x005FAA60); the secondary base at +0x130.
// Shape: the region reference is a named local (edi) kept across the second PeekWorld call (a named world local whose name member is
// pushed by address); the player GUI is read into a local right after that call, before the argument pushes; the two `else` arms
// end in tail jumps.
class CCharString { public: void* PStringData; };
class CRegion;
class CWorldMap { public:
    const CRegion& GetRegion(long index) const;    // 0x004FC180
};
class CWorld { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual CWorldMap* GetWorldMap();              // slot 12
    virtual const CWorldMap* PeekWorldMap() const; // slot 13 (+0x34) (FableWin.pdb)
    unsigned char _pad04[0x84 - 0x04];
    CCharString   CurrentWorldName;                // +0x84
    unsigned char _pad88[0xd5 - 0x88];
    unsigned char m_teleportAllowed;               // +0xD5 (name from use)
};
class CMiniMapDisplay { public:
    void InitialiseMiniMapFileLoading_Region(const CRegion& region, const CCharString& worldName, bool b);   // 0x00829D90
};
#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CPlayerGui
    static CCountedPointer<T> PClass;                                // 0x013B8790 ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@SIAAVCPlayerGui@@XZ (inline)
};
class CPlayerGui { public:
    CMiniMapDisplay& GetMiniMap();                 // 0x00437CE0 (NF306: Ego_r + FableWin QAEAAV; was CMiniMapDisplay* GetPMiniMapDisplay())
};
namespace NHeroInformationScreens {
class CBase { public:                                     // secondary base at +0x130
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual bool IsOpenedFromHeroInformationScreens();   // slot 3 (+0x0C)
};
}
class CTCBase { public:
    virtual ~CTCBase();                                           // slot 0 (0x00686830)
protected:
    const CWorld& PeekWorld() const;   // 0x00686A80 (Ego_r.pdb CTCBase, protected)
};
// Naming (NF481 gen): 0x005BC65C ?ProcessButtonAReleased@CTCInventoryBase@NInventory@@UAEXXZ (was ?ProcessButtonAReleased@CTCInventoryBase_Map@@QAEXXZ, MEMBER)
namespace NInventory { class CTCInventoryBase { public: virtual void ProcessButtonAReleased(void); }; }  // NF481: PDB declaration (bodiless, r3)
struct CTCInventoryBase_Map : public CTCBase {     // retail 0x130 bytes
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45();
    virtual void SelectItem(long index);           // slot 46 (+0xB8)
    unsigned char _pad04[0x1c - 0x04];
    long          InventorySelectionState;         // +0x1c
    unsigned char _pad20[0x130 - 0x20];
    void ProcessButtonAReleased();                 // 0x005BC65C
};
class CTCInventoryMap : public CTCInventoryBase_Map, public NHeroInformationScreens::CBase {
public:
    unsigned char _pad134[0x234 - 0x134];
    bool          WorldMapActive;                  // +0x234
    long          ActiveRegionIndex;               // +0x238
    void ResetPrimitiveHandles();                  // 0x005FC510 (NF306: Ego_r + FableWin; was ReleaseMapScreenPrimitives)
    private:
    void FindQuestsForActiveRegion();
    public:
              // 0x005FD0F0
    private:
    void FindTeleportsForActiveRegion();
    public:
           // 0x005FD1D0
    private: void TeleportToActiveRegion(); public:                 // 0x005FBFA0
    virtual void ProcessButtonAReleased();
};
void CTCInventoryMap::ProcessButtonAReleased()
{
    if (InventorySelectionState == 1) {
        if (WorldMapActive && ActiveRegionIndex > 0) {
            WorldMapActive = false;
            ResetPrimitiveHandles();
            const CRegion& region = PeekWorld().PeekWorldMap()->GetRegion(ActiveRegionIndex);
            const CWorld* world = &PeekWorld();
            CPlayerGui* gui = (&CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get());
            gui->GetMiniMap().InitialiseMiniMapFileLoading_Region(region, world->CurrentWorldName, false);
            FindQuestsForActiveRegion();
            FindTeleportsForActiveRegion();
            SelectItem(0);
            return;
        }
    } else if (InventorySelectionState == 0) {
        if (PeekWorld().m_teleportAllowed && !IsOpenedFromHeroInformationScreens()) {
            TeleportToActiveRegion();
            return;
        }
    }
    reinterpret_cast<NInventory::CTCInventoryBase*>(this)->NInventory::CTCInventoryBase::ProcessButtonAReleased();
}