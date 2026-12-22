// Leaf: ?StartBeamEffect@CTCKraken@@AAEXXZ
// CTCKraken::StartBeamEffect() -- spawn the BEAM_ATTACK effect at the head's MOUTH_DUMMY and attach its particle emitter to the kraken
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007FB6A0, length 457 bytes (+ int3 padding), esp frame, plain `ret`.
// Callees: CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0, CTCGraphicAppearance::GetDummyObject @
// 0x004C08C0, CDefClassBase::GetSubDef<CSpecialEffectsDef> @ 0x00669580, CSpecialEffectsDef::GetEffectFromString @ 0x00669D30
// (the shared bodies of both are visible and out of line), CreateEffectThing @
// 0x006E0880 (`__fastcall`), CVectorMap::LowerBound @ 0x0040F020 (inline GetInterface 0x4B = CTCDParticleEmitter, bitset word
// +0x28 bit 11), CTCDParticleEmitter::AttachToThing @ 0x006E0BE0, CBaseIntelligentPointer ctor @ 0x00A01B10 / SetPItem @ 0x00A01B90 / GetPItem @ 0x00A01B50 /
// dtor @ 0x00A01C10 (CIntelligentPointer<CThing> vtable 0x01238C6C).
// Strings: "MOUTH_DUMMY" @ 0x0126FA88, "BEAM_ATTACK" @ 0x0127203C.
// Layout (local model): retail CTCKraken ParentThing +0x04, PBeamWeaponEffect +0x34, KillBeamCounter +0x58 (PDB +0x3C / +0x68:
// the two STLport lists before them are 4 bytes in retail, 12 in the PDB). CThing GraphicAppearance +0x64, def +0x70, dead bit
// +0x91. The emitter attaches with type 0x2A at MOUTH_DUMMY.
// Shape: the def pointer and the zeroed effect type are declared BEFORE the GetDummyObject call (their stores lead the frame);
// the sub-def / effect lookup is one `&&` condition over the CDefClassReference and string temporaries (the ebx 1/3 flags and
// the bool in [esp+0Fh]); the new effect is assigned through a CIntelligentPointer temporary whose operator= names the item
// in a local (an inline `SetPItem(other.GetPItem())` schedules the `lea esi,[edi+34h]` before GetPItem); then IS_THING_ALIVE
// (IsDead() member form) and the out-parameter GetInterface.
// Name fix (agentNF6 2026-11-10): NGraphicAppearance::CTCGraphicAppearance::GetDummyObject 0x004C08C0 is ?GetDummyObject@CTCGraphicAppearance@NGraphicAppearance@@QBE_NABVCCharString@@JKAAVC3DVector@@AAVCRightHandedSet@@M@Z (Ego_r.pdb / FableWin.pdb): namespace NGraphicAppearance, const, position and orientation by reference.
#include "fable_compiler.h"
class CTCBase;
#include "engine/C3DVector.h"
class CRightHandedSet { public: C3DVector First; C3DVector Second; };
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
// The def classes come from the shared headers: the call at 0x00669580 is CDefClassBase::GetSubDef<CSpecialEffectsDef> (Ego_r.pdb, FableWin.pdb)
// with its shared body kept out of line; CSpecialEffectsDef::GetEffectFromString 0x00669D30 has its shared body visible and out of line (pick-any).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
namespace NGraphicAppearance {
class CTCGraphicAppearance { public:
    bool GetDummyObject(const CCharString& name, long zero1, unsigned long zero2, C3DVector& position, CRightHandedSet& orientation, float scale) const;   // 0x004C08C0
};
}
using NGraphicAppearance::CTCGraphicAppearance;
class CThing;
class CTCDParticleEmitter {
public:
    static CThing* __fastcall Create(long a0, C3DVector const&a1, bool a2);   // 0x006E0880 (Ego_r.pdb ?Create@CTCDParticleEmitter@@SIPAVCThing@@JABVC3DVector@@_N@Z)
private: public:                          // interface 0x4B
    void AttachToThing(CThing& thing, long attachType, const CCharString& helperName, long helperIndex, float offset);   // 0x006E0BE0
};
class CThing {
public:
    unsigned char  _pad00[0x20];
    unsigned long  m_presentBits[9];                  // +0x20 interface-present bitset
    CInterfaceMap  m_interfaces;                      // +0x44
    unsigned char  _pad54[0x10];
    CTCGraphicAppearance* PGraphicAppearance;         // +0x64
    unsigned char  _pad68[0x70 - 0x68];
    CDefPointer<const CDefClassBase> m_pDef;   // +0x70
    CDefPointer<const CDefClassBase> GetDef() const { return m_pDef; }
    unsigned char  _pad74[0x91 - 0x74];
    unsigned char  m_flags91;                         // +0x91 bit 0: dead
    bool IsDead() const { return (m_flags91 & 1) != 0; }
    template <class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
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
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {   // CIntelligentPointer<CThing>, vtable 0x01238C6C
public:
    CIntelligentPointer(T* item) : CBaseIntelligentPointer() { SetPItem(item); }
    CIntelligentPointer& operator=(const CIntelligentPointer& other)
    {
        T* item = other.GetPItem();
        SetPItem(item);
        return *this;
    }

public:
    T* GetPItem() const { return reinterpret_cast<T*>(CBaseIntelligentPointer::GetPItem()); }
public:
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem(reinterpret_cast<CBaseObject*>(item)); }
};
inline bool IS_THING_ALIVE(const CIntelligentPointer<CThing>& p)
{
    if (p.GetPItem() != 0) {
        if (!p.GetPItem()->IsDead())
            return true;
    }
    return false;
}

class CTCKraken { public:
    void*               __vftable;                    // +0x00
    CThing*             ParentThing;                  // +0x04
    unsigned char       _pad08[0x34 - 0x08];
    CIntelligentPointer<CThing> PBeamWeaponEffect;            // +0x34
    private:
    void StartBeamEffect();
    public:
};

void CTCKraken::StartBeamEffect()
{
    CDefPointer<const CSpecialEffectsDef> effects;
    long effectType = 0;
    C3DVector mouthPosition;
    CRightHandedSet orientation;
    ParentThing->PGraphicAppearance->GetDummyObject("MOUTH_DUMMY", 0, 0, mouthPosition, orientation, 1.0f);
    if (ParentThing->GetDef()->GetSubDef(&effects) &&
        effects->GetEffectFromString("BEAM_ATTACK", effectType)) {
        PBeamWeaponEffect = CIntelligentPointer<CThing>(CTCDParticleEmitter::Create(effectType, *(&mouthPosition), false));
        if (IS_THING_ALIVE(PBeamWeaponEffect)) {
            CTCDParticleEmitter* emitter;
            if (PBeamWeaponEffect.GetPItem()->GetInterface(&emitter, 0x4b))
                emitter->AttachToThing(*ParentThing, 0x2a, "MOUTH_DUMMY", 0, 0.0f);
        }
    }
}
