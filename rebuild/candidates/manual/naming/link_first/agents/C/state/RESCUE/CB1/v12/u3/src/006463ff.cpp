// NPlayerGui::CDrawQuestInfo::CQuestInfoElementBar::Update() -- track the bar's thing: refresh value/max and a red-to-green colour from its health, or re-acquire it by UID once its map's region is the current one
// Leaf: ?Update@CQuestInfoElementBar@CDrawQuestInfo@NPlayerGui@@UAE_NXZ
// Link-first (strong-copy rows, 2026-12-22): IS_THING_ALIVE is the shared engine/ThingAlive.h template under its PDB name (FableWin.pdb), kept out
//   of line (_NOINLINE), where the row had a strong same-file stand-in for 0x0040DCE0.
//   CThing, CThingPhysical and CIntelligentPointer come from the shared headers.
// Naming wave 18: the global stand-in g_pGame (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail 0x006463FF, 360 bytes, size-optimised TU (#pragma optimize("s"): ebp frame, `leave`, unaligned entry).
// Callees: IS_THING_ALIVE<CIntelligentPointer<CThingPhysical const> > 0x00655D04 (__fastcall), GetPItem 0x00A01B50,
// the game global 0x013B86A0 (+0x24 world: GetWorldMap slot 13, GetThingManager slot 3), CWorldMap::
// GetRegionNumberMapIsIn 0x004FC190, the current region 0x004FB150, CThingManager::GetPThingWithUID 0x0051ED80,
// IS_THING_ALIVE<CThing*> 0x0040DCE0 (__fastcall), CIntelligentPointer(const CThingPhysical*) 0x00655145, operator= 0x00655180,
// ~CBaseIntelligentPointer 0x00A01C10. Pool: 1.0f 0x0122DED8, 255.0f 0x01230014.
// Layout: Ego_r.pdb CQuestInfoElementBar shifted by -4 up to ThingUID: Value +0x1C, MaxValue +0x20, MinValue +0x24,
// Colour +0x28 (B,G,R,A), ThingValid +0x38, PThing +0x39 (unaligned: pack(1)), ThingUID +0x48, ThingMapNumber +0x50.
// Shape: the current-region call is the LEFT operand of `==` (VC keeps the source order of the compare and calls the
// right side first); the re-acquired pointer is a named local assigned with operator= (lea/push); the visible
// IS_THING_ALIVE body tells VC the address-taken `thing` does not escape, so it shares
// its frame word with the region compare's spill (0xC frame instead of 0x10).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_ITEM_NE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_MAXHEALTH
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingPhysical.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#pragma optimize("s", on)
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#include "rebuild_abi.h"
#include "engine/ThingAlive.h"
class CThingManager { public:
    CThing* GetPThingWithUID(unsigned __int64 uid);  // 0x0051ED80
};
class CWorldMap { public:
    long GetLoadedRegion() const;                  // 0x004FB150
public:
    long GetRegionNumberMapIsIn(long) const;   // 0x004FC190
};
class CWorld { public:
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual CThingManager* GetThingManager();      // slot 3 (+0x0c)
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual CWorldMap* GetWorldMap();              // slot 13 (+0x34)
};
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public: unsigned char _pad[0x24]; CWorld* World; };   // +0x24
namespace NPlayerGui {
bool CDrawQuestInfo::CQuestInfoElementBar::Update()
{
    if (IS_THING_ALIVE(PThing)) {
        if (PThing.Get()->IsInLimbo())
            return true;
        ThingMapNumber = PThing.Get()->GetCurrentMapNumber();
        Value = PThing.Get()->GetHealth();
        MinValue = 0.0f;
        MaxValue = PThing.Get()->GetMaxHealth();
        if (MaxValue > MinValue && Value >= MinValue && MaxValue >= Value) {
            float ratio = Value / (MaxValue - MinValue);
            if (ratio > 1.0f)
                ratio = 1.0f;
            Colour.R = (unsigned char)((1.0f - ratio) * 255.0f);
            Colour.G = (unsigned char)(ratio * 255.0f);
            Colour.B = 0;
        }
    } else if (ThingValid && ThingUID && ThingMapNumber) {
        CWorld* world = CMainGameComponent::Get()->World;
        CWorldMap* map = world->GetWorldMap();
        if (map->GetLoadedRegion() == map->GetRegionNumberMapIsIn(ThingMapNumber)) {
            CThing* thing = world->GetThingManager()->GetPThingWithUID(ThingUID);
            if (IS_THING_ALIVE(thing)) {
                CIntelligentPointer<const CThingPhysical> found((const CThingPhysical*)thing);
                PThing = found;
            }
        }
    }
    return true;
}
}
