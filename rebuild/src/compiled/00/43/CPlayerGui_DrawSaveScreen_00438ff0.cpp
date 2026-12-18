// CPlayerGui::DrawSaveScreen(const CEnginePrimitivePrepareInfo&) -- when the GUI tracks a hero-centre thing, find it by UID and forward the prepare info to its component 0x6A (virtual slot 11) if it has one
// Leaf: ?DrawSaveScreen@CPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z
// Grade: RELOCATION_MATCH (retry 10, RTM 3077) -- the map Find written as the ternary entry pick (`((it == last || kind < it->kind) ? last : it)->tc`, the landed 0x00584157 idiom): the component loads straight into ecx
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00438FF0, length 116 bytes, `ret 4`.
// Names: Ego_r.pdb 0x0044C1D0 / FableWin.pdb 0x01A7D0E0 ?DrawSaveScreen@CPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z (engine/CPlayerGui.h,
//   P2_PG_1 opt-in); the landed caller 0x0069E980 (NDisplayView::CView3DBase) binds the spelling. P2_PG_1 (2026-12-18): was ?DrawSaveScreen@CPlayerGui@@QAEXJ@Z
//   on a row-local CPlayerGui (the parameter typed long); the class now comes from engine/CPlayerGui.h (_CTOR: World +0x04, _MEMBERS:
//   HeroCentreUID +0x2a8), the world / thing / component models stay row-local (unchanged debt: World is read through the local CWorld_Retail view).
// Callees: the world's GetThingManager (virtual slot 3, +0x0c), CThingManager::GetThingWithUID(__int64) @ 0x0051ED80
// (manifest label CStopWatch::GetTicks is propagated), the component map's LowerBound @ 0x0040F020, the component's
// virtual slot 11 (+0x2c).
// Layout: CPlayerGui World +0x04 (engine/CPlayerGui.h), HeroCentreUID retail +0x2a8 (PDB +0x2b8); the thing's component
// mask at +0x20 (kind 0x6a = word 3 bit 10, `test ch,4` on +0x2c) and map at +0x44 (the chunk-141 model).
// Shape: `if (uid > 0)` on the unsigned 64-bit id (`ja`/`jbe` pair); the component comes from the inline accessor that
// leaves its result UNSET when the mask bit is clear (chunk 141), so the absent path reads a dead stack word.
#define FABLE_RETAIL_CTHINGMANAGER_ADDDEADLIST
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "engine/CThingManager.h"
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
#define FABLE_RETAIL_CPLAYERGUI_CTOR
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_LAYOUT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CPLAYERGUI_SELFROWS_P2_PG_1
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerGui.h"
#include "fable_compiler.h"
struct CTCBase_Retail {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void DrawSaveScreen(const CEnginePrimitivePrepareInfo& info);   // slot 11 (+0x2c)
};
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class TCompare> class CVectorMap;
typedef std::pair<ETCInterfaceType, CTCBase*> STCEntry_Retail;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    STCEntry_Retail* m_pFirst;
    STCEntry_Retail* m_pLast;
    STCEntry_Retail* m_pEnd;
    STCEntry_Retail* LowerBound(const ETCInterfaceType& kind);         // 0x0040F020
    FABLE_FORCEINLINE CTCBase_Retail* Find(long kind)
    {
        STCEntry_Retail* it = LowerBound((ETCInterfaceType)kind);
        return ((CTCBase_Retail*)((it == m_pLast || kind < it->first) ? m_pLast : it)->second);
    }
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CTCMap_Retail;
struct CThing_Retail {
    unsigned char  _pad00[0x20];
    unsigned long  m_tcMask[8];                             // +0x20
    unsigned char  _pad40[4];
    CTCMap_Retail  m_tcs;                                   // +0x44
    FABLE_FORCEINLINE unsigned long HasTC(long kind) const { return m_tcMask[kind >> 5] & (1UL << (kind & 31)); }
};
FABLE_FORCEINLINE CTCBase_Retail* GetTCIfPresent(CThing_Retail* thing, long kind)
{
    CTCBase_Retail* tc;                                     // deliberately unset when the component is absent
    if (thing->HasTC(kind))
        tc = thing->m_tcs.Find(kind);
    return tc;
}

struct CThingManager_Retail {
    CThing_Retail* GetThingWithUID(unsigned __int64 uid);   // 0x0051ED80
};
struct CWorld_Retail {
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual CThingManager_Retail* GetThingManager();        // slot 3 (+0x0c)
};

void CPlayerGui::DrawSaveScreen(const CEnginePrimitivePrepareInfo& info)
{
    if (HeroCentreUID > 0) {
        CThing_Retail* thing = reinterpret_cast<CThing_Retail*>(reinterpret_cast<CThingManager*>((((CWorld_Retail*)World)->GetThingManager()))->CThingManager::GetPThingWithUID((unsigned __int64)(HeroCentreUID)));
        if (thing) {
            if (CTCBase_Retail* tc = GetTCIfPresent(thing, 0x6a))
                tc->DrawSaveScreen(info);
        }
    }
}