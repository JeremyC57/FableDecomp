// Leaf: ?IsRunnable@CAIStateGroup_MinionReactToNoise@@UAE_NXZ
// Respell (agent BEH60, 2026-12-07): was ?IsRunnable@CAIStateGroupMinionReactToNoiseMethods@@QAE_NXZ (made-up stand-in class over a row-local CAIStateGroupBase
//   and the flat header); the PDB spelling (Ego_r + FableWin) at retail vftable 0x0128A104 slot 11, on the header's existing VIRTUAL_MODEL over the polymorphic
//   CAIStateGroupBase (_MEMBERS, GetWorld from _GOTOBED_WORLD); the stand-in getters stay as a row-local view (BEH59 rS2 recipe).
// CAIStateGroup_MinionReactToNoise::IsRunnable() -- within two minutes of the last interaction, when not already investigating: a perceived noise maker inside the creature's home with no earlier noise message from home starts an investigation (records the noise position and posts a 2-second noise message)
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 18: the global stand-in FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
//   Bind2 first-pointer store hoist above the GetPItem call as in retail), a local copy of CMainGameComponent::GetConstantFPS() taken before the
//   AddMessage argument calls (retail spills it), and two unused named float locals at entry (E-19 symbol-count re-key: fiadd)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0091CDC0, length 384 bytes.
// Callees: CWorld::GetFrame @ 0x0049D870, the inlined GetInterface 0x34 (CTCPerceiveThing, bit 20 of +0x24),
//          CTCPerceiveThing::GetPerceivedThing @ 0x007446A0, CThing::GetPos @ 0x004C73D0, CBaseIntelligentPointer::
//          GetPItem @ 0x00A01B50 (the creature's PHome +0x168), CAIStateGroupBase::GetWorld @ 0x008FCFC0,
//          CMessageEventFilter_IsOriginatedByThing ctor @ 0x006AF290, CMessageEventManager::FindMostRecentMessage<
//          CFilter_Bind2<...>> @ 0x008D46D0 / AddMessage @ 0x00687540 (world +0x60), CThingBuilding::IsPointInside
//          @ 0x0082D000, __ftol2 @ 0x00BFEA70.
// Globals: CMainGameComponent::GetConstantFPS() @ 0x01375550, 120.0f @ 0x0128FF64.
// Shape: the frame-rate operand is read before the frame call (right operand first); the filter chain is
//          `IsOfType(0x1f) && IsOriginatedByThing(home)` bound by pointers; every exit returns InvestigatingNoise.
// Layout: engine/CAIStateGroup_MinionReactToNoise.h (NoisePosition +0x14, InvestigatingNoise +0x20, FoundNoiseMaker
//          +0x21, FrameOfLastInteraction +0x24); PBrain is the first dword at +0x04.
// Name fix (agentNF5 2026-11-10): CMessageEventManager::AddMessage 0x00687540 is ?AddMessage@CMessageEventManager@@QAEPAVCMessageEvent@@W4EMessageEventType@@KABVC3DVector@@PAVCThing@@2MMJ@Z (Ego_r.pdb / FableWin.pdb): EMessageEventType, a const C3DVector reference, CMessageEvent* result.
enum EMessageEventType;                            // MS forward enum (CMessageEventManager::AddMessage 0x00687540 takes it)
#include "fable_compiler.h"
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTONOISE_VIRTUAL_MODEL
#include "engine/CAIStateGroup_MinionReactToNoise.h"

class CTCBase;
// agentNF15: the stand-in CInterfaceMap struct is the explicit specialisation of CVectorMap<ETCInterfaceType, CTCBase*> (the landed
//   0x0074EE90 idiom); 0x0040F020 is its LowerBound (NF14 / established spelling).
enum ETCInterfaceType { };
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class C> class CVectorMap;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    typedef std::pair<ETCInterfaceType, CTCBase*> value_type;
    value_type* _M_start;                                   // +0x00 (the STLport vector)
    value_type* _M_finish;                                  // +0x04
    value_type* LowerBound(const ETCInterfaceType& key);    // 0x0040F020
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
#pragma auto_inline(off)
// inline + noinline: this TU's copy is pick-any (COMDAT selection 2), as the owners 0x0040F020 / 0x004365B0 and every other landed copy emit it (was a strong selection-1 copy).
inline __declspec(noinline) CInterfaceMap::value_type* CInterfaceMap::LowerBound(const ETCInterfaceType& key)
{
    value_type* f = _M_start;
    long count = _M_finish - _M_start;
    while (count > 0) {
        long half = count / 2;
        if (f[half].first < key) { f += half + 1; count -= half + 1; } else count = half;
    }
    return f;
}
#pragma auto_inline(on)
#include "engine/C3DVector.h"
class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];             // +0x20
    CInterfaceMap m_interfaces;                 // +0x44
    const C3DVector& GetPos() const;             // 0x004C73D0
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)interfaceType;
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->_M_finish || interfaceType < it->first)
                it = map->_M_finish;
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
};
class CTCPerceiveThing { public:                       // interface 0x34
    unsigned char _pad[0x32];
    bool CanHear;                               // +0x32 (descriptive)
    const CThing* GetPerceivedThing() const;                // 0x007446A0 Ego_r/FableWin ?GetPerceivedThing@CTCPerceiveThing@@QBEPBVCThing@@XZ (agentNF16)
};
class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};
class CThingAICreature : public CThing { public:
    unsigned char _pad2[0x168 - 0x4c];
    CIntelligentPointer<CThing> PHome;              // +0x168
};
class CMessageEventFilter_IsOfType { public:
    long m_type;
    CMessageEventFilter_IsOfType(long type) : m_type(type) { }
};
class CMessageEventFilter_IsOriginatedByThing { public:
    unsigned __int64 UID;
    CMessageEventFilter_IsOriginatedByThing(const CThing* thing);    // 0x006AF290
};
template<class A, class B> class CFilter_Bind2 { public:
    const A* m_pFirst;
    const B* m_pSecond;
    CFilter_Bind2(const A& a, const B& b) : m_pFirst(&a), m_pSecond(&b) { }
};
template<class A, class B> inline CFilter_Bind2<A, B> operator&&(const A& a, const B& b) { return CFilter_Bind2<A, B>(a, b); }
class CMessageEvent;
class CMessageEventManager { public:
    CMessageEvent* FindMostRecentMessage(const CFilter_Bind2<CMessageEventFilter_IsOfType,
                                         CMessageEventFilter_IsOriginatedByThing>& filter);   // 0x008D46D0
    CMessageEvent* AddMessage(EMessageEventType type, unsigned long duration, const C3DVector& pos, CThing* from, CThing* about, float a, float b, long c);   // 0x00687540
};
class CWorld { public:
    unsigned char _pad[0x60];
    CMessageEventManager* PMessageManager;      // +0x60
public:
    static long __fastcall GetFrame();   // 0x0049D870
};
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingAICreature* PCreature;                // +0x18
};

// Row-local forceinline view (no symbol; BEH59 rS2 form): the stand-in getters over the header's flat NoisePosition_X/Y/Z and the base PBrain.
struct CReactToNoiseView : CAIStateGroup_MinionReactToNoise {
    CThingAICreature* GetCreature() const { return PBrain->PCreature; }
    C3DVector& NoisePosition() { return *(C3DVector*)&NoisePosition_X; }
};

extern "C" int StandInSink(int, int);
#pragma auto_inline(off)
CMessageEvent* CMessageEventManager::FindMostRecentMessage(const CFilter_Bind2<CMessageEventFilter_IsOfType,
                                         CMessageEventFilter_IsOriginatedByThing>& filter)
{
    int hc = 0;
    { const unsigned char* b = (const unsigned char*)&filter; for (unsigned i = 0; i < sizeof(filter); ++i) hc += b[i]; }
    { const unsigned char* b = (const unsigned char*)filter.m_pFirst; for (unsigned i = 0; i < sizeof(*filter.m_pFirst); ++i) hc += b[i]; }
    { const unsigned char* b = (const unsigned char*)filter.m_pSecond; for (unsigned i = 0; i < sizeof(*filter.m_pSecond); ++i) hc += b[i]; }
    return (CMessageEvent*)StandInSink(hc, 10);
}
#pragma auto_inline(on)
// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x0082D000 ?IsPointInside@CThingBuilding@@QBE_NABVC3DVector@@@Z (was ?IsPointInside@CThing@@QAE_NABVC3DVector@@@Z)
class CThingBuilding { public: bool IsPointInside(C3DVector const&) const; };
bool CAIStateGroup_MinionReactToNoise::IsRunnable()
{
    float u0 = 0.0f;   // E-19 symbol-count re-key (no bytes)
    float u1 = 0.0f;
    long fps = CMainGameComponent::GetConstantFPS();
    if ((float)CWorld::GetFrame() > (float)(fps * 120.0f + FrameOfLastInteraction))
        return false;
    if (!InvestigatingNoise) {
        CTCPerceiveThing* perceive;
        ((CReactToNoiseView*)this)->GetCreature()->GetInterface(&perceive, 0x34);
        const CThing* noise = perceive->GetPerceivedThing();
        if (noise) {
            const C3DVector& noisePos = noise->GetPos();
            CThing* home = ((CReactToNoiseView*)this)->GetCreature()->PHome.GetPItem();
            if (home) {
                CMessageEventManager* messages = GetWorld().PMessageManager;
                if (!messages->FindMostRecentMessage(CMessageEventFilter_IsOfType(0x1f)
                        && CMessageEventFilter_IsOriginatedByThing(((CReactToNoiseView*)this)->GetCreature()->PHome.GetPItem()))
                    && perceive->CanHear && reinterpret_cast<const CThingBuilding*>(home)->IsPointInside(noisePos)) {
                    ((CReactToNoiseView*)this)->NoisePosition() = noisePos;
                    CThingAICreature* creature = ((CReactToNoiseView*)this)->GetCreature();
                    long fps2 = CMainGameComponent::GetConstantFPS();
                    messages->AddMessage((EMessageEventType)(0x1f), (unsigned long)((float)fps2 * 2.0f), ((CReactToNoiseView*)this)->NoisePosition(),
                        creature, creature->PHome.GetPItem(), 0.0f, 0.0f, 0);
                    InvestigatingNoise = true;
                    FoundNoiseMaker = false;
                }
            }
        }
    }
    return InvestigatingNoise;
}