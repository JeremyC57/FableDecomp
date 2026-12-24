// CTCCreatureTintEffect::CTCCreatureTintEffect(CThing* parent) -- constructor: CTCBase, null def, zero timers and fade flag, an empty tint vector; load SPECIAL_ABILITIES_CREATURE_TINT_DEF, collect the things the parent carries into TintList, then Reset()
// Leaf: ??0CTCCreatureTintEffect@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCCreatureTintEffect@@QAE@AAVCThing@@@Z).
// Retail: Fable.exe (TLC, VC7.1) @ 0x007CF110, 278 bytes. `ret 4`; vtable 0x0126F13C (manifest labels the row CTCBurntEffect: wrong, see Reset 0x007CEDE0).
// Callees: CTCBase::CTCBase(CThing&) 0x00686800; CCharString(const char*, long) 0x0099EBF0, ~CCharString 0x0099EAE0;
//   CGameDefinitionManager::Get 0x0044C6B0 (__fastcall, twice); CDefinitionManager::GetGlobalIndexFromClassIndex
//   0x009AD390; CDefinitionManager::GetDef<CSpecialAbilitiesCreatureTintDef> 0x007CF2E0;
//   CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x0040F020 (non-const); CTCCarrying::GetAllCarriedThings 0x006A2220;
//   vector<CIntelligentPointer<CThing> >::reserve 0x0077E580; the random-access
//   std::__copy<CThing**, back_insert_iterator<..>, int> 0x007CE1F0 (__fastcall); free 0x00BFEA14; CTCCreatureTintEffect::Reset 0x007CEDE0 (landed).
// Layout (retail, as in the landed Reset 0x007CEDE0): CTCBase +0x00..+0x0b, PDef +0x0c, CurTime +0x10, FadeInTime +0x14, StartFadeOut +0x18,
//   FadeOutTimeStart +0x1c, FadeOutTime +0x20, TintList +0x24 (12-byte STLport vector), Color[4] +0x30. The class of
//   engine/CTCCreatureTintEffect.h declares no constructor and no Reset, so this row keeps a local one, as its twin 0x007CDFE0 does.
// Form: the text of the twin constructor 0x007CDFE0 (engine headers, shared STLport vector, back_inserter and inline copy()); it replaces the
//   local models of the vector, the inserter and __copy. FABLE_RETAIL_CINTELLIGENTPOINTER_COPY makes the emitted __copy equal to 0x007CE1F0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCCARRYING_ALLCARRIED
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_COPY_GENERIC_INLINE
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CTCCarrying.h"
#include "engine/CGameDefinitionManager.h"

class CSpecialAbilitiesCreatureTintDef;
class CTCCreatureTintEffect : public CTCBase {
public:
    CTCCreatureTintEffect(CThing& parent);
    virtual ~CTCCreatureTintEffect();
    virtual void OnRemove();                                             // slot 2, 0x007CF0A0
    virtual bool HasFrameUpdate() const;                                 // slot 8, 0x007CF380
    virtual void FrameUpdate();                                          // slot 9, 0x007CEE40
    virtual void OnKill();                                               // slot 14, 0x007CF090
    virtual ETCInterfaceType GetInterfaceType() const;                   // slot 21, 0x007CF350
    virtual CCharString GetClassTypeName() const;                        // slot 22, 0x007CF360
    void Reset();                                                        // 0x007CEDE0
private:
    CDefPointer<const CSpecialAbilitiesCreatureTintDef> PDef;            // +0x0C
    long CurTime;                                                        // +0x10
    long FadeInTime;                                                     // +0x14
    bool StartFadeOut;                                                   // +0x18
    long FadeOutTimeStart;                                               // +0x1C
    long FadeOutTime;                                                    // +0x20
    std::vector<CIntelligentPointer<CThing> > TintList;                  // +0x24
    long Color[4];                                                       // +0x30
};

CTCCreatureTintEffect::CTCCreatureTintEffect(CThing& parent)
    : CTCBase(parent), CurTime(0), FadeInTime(0), StartFadeOut(false), FadeOutTimeStart(0), FadeOutTime(0)
{
    long def_index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex("SPECIAL_ABILITIES_CREATURE_TINT_DEF", 1);
    CGameDefinitionManager::Get().GetDef(def_index, &PDef);
    CTCCarrying* carrying;
    if (GetParentThing().GetTC(&carrying))
    {
        std::vector<CThing*> things;
        carrying->GetAllCarriedThings(things);
        TintList.reserve(things.size());
        std::copy(things.begin(), things.end(), std::back_inserter(TintList));
    }
    Reset();
}
