// CTCDoor::Close() -- start the door closing: play the close sound and the def's close animation, switch the navigation
// blocker and the obstacle flag on, fire the def's close event on the thing, and force a frame update
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00730DD0, 446 bytes (+ int3 padding), `ret`.
// Leaf: ?Close@CTCDoor_Methods@@QAEXXZ
// Link-first (strong-copy rows, 2026-12-22): GetSubDef<CAppearanceDef> 0x0042B0A2 is the shared template of engine/CDefinitionManager.h under its PDB
//   name, body visible, where the row defined its own strong CThingBaseDef / CDefClassBase member; the def classes come from the shared headers.
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Shape: (AdvB + B) the base def is read through `CThingBaseDef* baseDef = Parent()->GetPBaseDef();` (CDefPointer
//   `operator T*`: the by-value temporary is converted and released at the `;`, giving retail's folded inc/dec
//   copy+release before GetSubDef), `def` declared after that line, DecRefToZero(long&) in the release, and the
//   GetInterface out-store as one ternary (this in edi, map in esi as retail).
// Layout: engine/CTCDoor.h (+0x04 m4 = CTCBase::ParentThing, +0x12 Opening, +0x13 Closing, +0x20 PDef); CThing +0x60 event sink,
// +0x70 PBaseDef (retail); CDoorDef +0x30/+0x34 open/close event words (names inferred).
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CAPPEARANCEDEF_COMPLETE
#define FABLE_RETAIL_CANIMFILTER
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#define FABLE_RETAIL_CANIMATIONENTRY_ACCESSORS
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAPPEARANCEDEF_SIZE_BODY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingBaseDef.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAppearanceDef.h"
#include "engine/CAnimFilterBase.h"
// The home of ??_GCAnimFilterNoGroup, 0x00429A45, is a size-mode copy: this TU's pick-any copy is compiled the same way.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
#include "engine/CAnimFilterNoGroup.h"
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#include "engine/CDefinitionManager.h"
#include "engine/CTCDoor.h"

struct CTCBaseInterface;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
class CTCBase;
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

namespace { extern const CCharString SDoorCloseAnim; }   // 0x013BAD38
// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x005DC340 ?GetAnim@CAnimationSet@@QBEABVCAnimationEntry@@ABVCCharString@@JABVCAnimFilterBase@@@Z (was ?GetAnimation@CAnimationSet@@QBEPBVCAnimationEntry@@ABVCCharString@@JABVCAnimFilterBase@@@Z)
struct CBlendPair {
    float m_first;
    float m_second;
    CBlendPair() : m_first(0.0f), m_second(0.0f) { }
};
#include "engine/EAnimUpdateMode.h"
class CAnimInit { public:                              // 0x2c bytes
    long          Mode;
    unsigned char AnimType;
    bool          Flag05;
    long          AnimIndex;
    float         Scales[3];
    CBlendPair    Blend;                        // +0x18
    unsigned long Flags;
    long          Arg24;
    long          Percent;
    void Init(unsigned char type, unsigned long typeFlags, long anim, EAnimUpdateMode updateMode, bool looping, unsigned long flags, long priority);   // 0x0070C050 Ego_r/FableWin ?Init@CAnimInit@@QAEXEKJW4EAnimUpdateMode@@_NKJ@Z (agentNF16: was Set)
    CAnimInit(long animType, long arg24, long animIndex, long mode, bool flag05, unsigned long flags, long percent)
    {
        Init((unsigned char)(animType), arg24, animIndex, (EAnimUpdateMode)(mode), flag05, flags, percent);
    }
};
class CAnimateThing { public:
    void SetMainAnim(const CAnimInit& init, long mode, long delay);   // 0x0070D580
};
class CTCAnimationComplex { public:
    CAnimateThing& GetAnimation();              // 0x0070B460
};
class CTCSwitchableNavigation { public: void SetAsBlockingNavigation(bool blocking); };   // 0x00787580 (Ego_r + FableWin; NF292, was SetBlocking)
class CTCObstacle { public:                            // interface 9
    unsigned char _pad00[0x10];
    bool          Enabled;                      // +0x10
};
struct CThingEventSink {                        // the thing's +0x60 object; slot 85 (+0x154) takes the def's event word
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
    virtual void TriggerEvent(long event);      // slot 85
};
class CThingSoundEmitter;
class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];             // +0x20 UsingComponents
    CInterfaceMap m_interfaces;                 // +0x44 Components
    unsigned char _pad54[0xc];
    CThingEventSink* PEventSink;                // +0x60
    unsigned char _pad64[0x70 - 0x64];
    CDefPointer<const CThingBaseDef> PBaseDef;        // +0x70
    FABLE_FORCEINLINE bool HasTC(long interfaceType) const
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31)))
            return true;
        return false;
    }
    template<class T> FABLE_FORCEINLINE T* GetTC(long interfaceType)
    {
        long type = interfaceType;
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound((const ETCInterfaceType&)type);
        return (T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
    }
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            long type = interfaceType;
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound((const ETCInterfaceType&)type);
            *ppOut = (T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
            return true;
        }
        return false;
    }
    CDefPointer<const CThingBaseDef> GetPBaseDef() const { return PBaseDef; }
    void SetForceFrameUpdate(bool force);       // 0x004C7C60
};
class CDoorDef { public:
    unsigned char _pad00[0x30];
    long OpenEvent;                             // +0x30
    long CloseEvent;                            // +0x34
};

struct CTCDoor_Methods : CTCDoor {
    CThing* Parent() const { return (CThing*)m4; }
    const CDoorDef* Def() const { return (const CDoorDef*)PDef_Object; }
    FABLE_FORCEINLINE CTCAnimationComplex* GetAnimationComplex() const
    {
        CTCAnimationComplex* complex;
        if (Parent()->HasTC(0x5a))
            complex = Parent()->GetTC<CTCAnimationComplex>(0x5a);
        return complex;
    }
    void PlaySoundW(const CCharString& soundName);   // 0x00730A00
    void Close();
};

void CTCDoor_Methods::Close()
{
    CAnimateThing& animate = GetAnimationComplex()->GetAnimation();
    Closing = true;
    Opening = false;
    {
        CCharString sound("DOOR_CLOSE");
        PlaySoundW(sound);
    }
    const CThingBaseDef* baseDef = Parent()->GetPBaseDef().operator->();
    CDefPointer<const CAppearanceDef> def;
    baseDef->GetSubDef(&def);
    const CAnimationEntry* entry = &def->Animation.GetAnim(SDoorCloseAnim, 0, CAnimFilterNoGroup());
    CAnimInit init(6, 0, entry->BankIndex, 1, false, 0, 100);
    animate.SetMainAnim(init, 1, 0);
    CTCSwitchableNavigation* navigation;
    if (Parent()->GetInterface(&navigation, 0x79))
        navigation->SetAsBlockingNavigation(true);
    CTCObstacle* obstacle;
    if (Parent()->GetInterface(&obstacle, 9))
        obstacle->Enabled = true;
    long event = Def()->CloseEvent;
    if (event) {
        CThingEventSink* sink = Parent()->PEventSink;
        if (sink)
            sink->TriggerEvent(event);
    }
    Parent()->SetForceFrameUpdate(true);
}