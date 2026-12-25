// CAIStateGroup_MinionGuardBribed::Update() -- hold the main player's character; while the state stays valid and the hero lives, look away from the hero (at the point mirrored through the creature) and idle, whistling (WHISTLE_GUARD_BRIBED) at random intervals; afterwards stop the whistle, clear the village's bribe frame and Terminate()
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Grade: RELOCATION_MATCH (retry A 11a) -- the mirrored look point is a named C3DVector local (materialised, Z-first), the player character goes through an inline GetPCharacter() accessor (lea ecx,[eax+34h]), the first delay is an unsigned long added last (frame + min + delay) and the repeat target is `next = frame + delay; next += min;`
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00929B10, length 785 bytes (+ int3 padding), plain `ret` (virtual), `and esp,-8` frame.
// Callees: GetPPlayerManager @ 0x008FCF80, CPlayerManager::GetMainPlayer const @ 0x00449960, CBaseIntelligentPointer ctor
// @ 0x00A01B10 / GetPItem @ 0x00A01B50 / SetPItem @ 0x00A01B90 / dtor @ 0x00A01C10, GetPWorld @ 0x008FCFC0, GetPWorldSeed
// @ 0x008FCFD0, GFROR13 @ 0x00497890 (__fastcall), CWorld::GetWorldFrame @ 0x0049D870 (static), the state's virtual slot 11
// (+0x2c, still valid), CThing::GetPos @ 0x004C73D0, AIAction_LookAtPos @ 0x0097D580, AIAction_DoNothing @ 0x0097E200,
// CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0, the sound component's PlaySound @ 0x0066BD00 /
// StopSample @ 0x0066ADD0, CVectorMap::LowerBound @ 0x0040F020, CTCVillageMember::GetPVillage @ 0x007EE540, Terminate @ 0x008FCF40.
// Data: whistle delay ranges @ 0x0138CB98/0x0138CB9C (first) and 0x0138CBA0/0x0138CBA4 (repeat); g_InvalidSoundHandle @ 0x0129D25C;
// "WHISTLE_GUARD_BRIBED" @ 0x01291A00; 0.0027777f turn speed (immediate).
// Layout: local model (PBrain +4; brain PCreature +0x18; player +0x34 CIntelligentPointer to the character; presence bits +0x20,
// interface map +0x44; interface 0x10 = sound component, 0x23 = CTCVillageMember; village bribe frame +0xA8).
// Shape: the random delays are a static CWorld random called through (&GetWorld()) (the discarded call); the in-loop sound lookup
// inlines the vector-map lower_bound, the after-loop one calls it.
// Name fix (agentNF5 2026-11-10): CAIStateGroupBase::AIAction_LookAtPos 0x0097D580 is protected, EAIActionReturn(EAIActionRepeat, C3DVector, long, float) (?AIAction_LookAtPos@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@VC3DVector@@JM@Z, Ego_r.pdb / FableWin.pdb).
enum EAIActionRepeat;                         // MS forward enum
#include "fable_compiler.h"
class CTCBase;
#include "engine/C3DVector.h"
class CCharString { public:
    void* m_pData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                             // 0x0099EAE0
};
// agentNF16: the stand-in CInterfaceMap struct is the explicit specialisation of CVectorMap<ETCInterfaceType, CTCBase*> (the landed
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
    static FABLE_FORCEINLINE value_type* LowerBoundInline(value_type* start, value_type* end, long key)
    {
        long len = end - start;
        value_type* it = start;
        while (len > 0) {
            long half = len / 2;
            value_type* middle = it + half;
            if (middle->first < key) {
                it = middle + 1;
                len = len - half - 1;
            } else
                len = half;
        }
        return it;
    }
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
class CThing : public CBaseObject { public:
    unsigned char _pad0[0x20 - 0x08];
    unsigned long m_presentBits[9];             // +0x20
    CInterfaceMap m_interfaces;                 // +0x44
    unsigned char _pad4c[0x91 - 0x4c];
    unsigned char m_flags91;                    // +0x91 bit 0: dead
    const C3DVector& GetPos() const;       // 0x004C73D0
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1u << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)interfaceType;
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            *ppOut = (T*)((it == map->_M_finish || interfaceType < it->first) ? map->_M_finish : it)->second;
            return true;
        }
        return false;
    }
    template<class T> FABLE_FORCEINLINE bool GetInterfaceInline(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1u << (interfaceType & 31))) {
            CInterfaceMap::value_type* end = m_interfaces._M_finish;
            CInterfaceMap::value_type* it = CInterfaceMap::LowerBoundInline(m_interfaces._M_start, end, interfaceType);
            *ppOut = (T*)((it == end || interfaceType < it->first) ? end : it)->second;
            return true;
        }
        return false;
    }
};
class CThingPlayerCreature : public CThing { public: };
class CTCSoundPlayer { public:                           // interface 0x10
public:
    void StopAttachedSound(unsigned long);   // 0x0066ADD0
    unsigned long PlayAttachedCriteria(const CCharString&, bool, bool, bool, long);   // 0x0066BD00
};
class CTCVillage { public:
    unsigned char _pad[0xa8];
    long BribedFrame;                           // +0xA8
};
class CTCVillageMember { public:                       // interface 0x23
    CTCVillage* GetPVillage() const;                    // 0x007EE540
};
class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
struct CIntelligentPointerPlayerCreature : CBaseIntelligentPointer {   // CIntelligentPointer<CThingPlayerCreature>, vtable 0x01231C4C
    virtual void v00();
    FABLE_FORCEINLINE CIntelligentPointerPlayerCreature(CThing* item) : CBaseIntelligentPointer() { SetPItem((CBaseObject*)item); }
};
FABLE_FORCEINLINE bool IS_THING_ALIVE(const CBaseIntelligentPointer& p)
{
    if (((CThing*)p.GetPItem()) != 0) {
        if (!(((CThing*)p.GetPItem())->m_flags91 & 1))
            return true;
    }
    return false;
}
class CPlayer { public:
    unsigned char _pad[0x34];
    CBaseIntelligentPointer PCharacter;         // +0x34
    const CBaseIntelligentPointer& GetPCharacter() const { return PCharacter; }
};
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
long __fastcall GFROR13(unsigned long value);   // 0x00497890
class CWorld { public:
    static long __fastcall GetFrame();                // 0x0049D870
    static FABLE_FORCEINLINE unsigned long Random(unsigned long range, unsigned long* seed)
    {
        *seed = *seed * 0x24A1U + 0x24DFU;
        *seed = GFROR13(*seed);
        return range ? *seed % range : 0;
    }
};
extern unsigned long g_InvalidSoundHandle;      // 0x0129D25C
extern long g_BribedWhistleFirstMin;            // 0x0138CB98
extern long g_BribedWhistleFirstMax;            // 0x0138CB9C
extern long g_BribedWhistleRepeatMin;           // 0x0138CBA0
extern long g_BribedWhistleRepeatMax;           // 0x0138CBA4
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
};
enum EAIActionReturn { };
class CAIStateGroupBase { public:
#define VF(n) virtual void v##n();
    VF(0) VF(1) VF(2) VF(3) VF(4) VF(5) VF(6) VF(7) VF(8) VF(9) VF(10)
    virtual bool IsStillValid();                // slot 11 (+0x2c)
    CAIBrain* PBrain;                           // +0x04
    CThing* GetCreature() const { return PBrain->PCreature; }
    protected:
    const CPlayerManager& PeekPlayerManager() const;    // 0x008FCF80
    public:
protected:
    CWorld& GetWorld() const;                        // 0x008FCFC0 ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ (Ego_r/FableWin, protected; agentNF16: was GetPWorld)
public:
    protected:
    unsigned long* GetPWorldSeed() const;             // 0x008FCFD0
    public:
    void Terminate();                           // 0x008FCF40
    protected:
    EAIActionReturn AIAction_LookAtPos(EAIActionRepeat repeat, C3DVector pos, long flags, float turnSpeed);   protected: // 0x0097D580
    EAIActionReturn AIAction_DoNothing(); public:                  // 0x0097E200
};
struct CAIStateGroup_MinionGuardBribed : CAIStateGroupBase {
    virtual void Update();
};

void CAIStateGroup_MinionGuardBribed::Update()
{
    CIntelligentPointerPlayerCreature hero(((CThing*)PeekPlayerManager().GetMainPlayer().GetPCharacter().GetPItem()));
    unsigned long delay = GetWorld().Random(g_BribedWhistleFirstMax - g_BribedWhistleFirstMin, GetPWorldSeed());
    long nextWhistle = CWorld::GetFrame() + g_BribedWhistleFirstMin + delay;
    unsigned long sample = g_InvalidSoundHandle;
    while (IsStillValid() && IS_THING_ALIVE(hero)) {
        C3DVector heroPos = ((CThing*)hero.GetPItem())->GetPos();
        const C3DVector& here = GetCreature()->GetPos();
        C3DVector lookPos = here * 2.0f - heroPos;
        if (AIAction_LookAtPos((EAIActionRepeat)(1), lookPos, 0x11, 0.0027777f) != 2)
            break;
        if (AIAction_DoNothing() != 4)
            break;
        if (GetWorld().GetFrame() >= nextWhistle) {
            CTCSoundPlayer* sound;
            if (GetCreature()->GetInterfaceInline(&sound, 0x10))
                sample = sound->PlayAttachedCriteria("WHISTLE_GUARD_BRIBED", 0, 0, 0, -1);
            delay = GetWorld().Random(g_BribedWhistleRepeatMax - g_BribedWhistleRepeatMin, GetPWorldSeed());
            nextWhistle = CWorld::GetFrame() + delay;
            nextWhistle += g_BribedWhistleRepeatMin;
        }
    }
    if (sample != g_InvalidSoundHandle) {
        CTCSoundPlayer* sound;
        if (GetCreature()->GetInterface(&sound, 0x10))
            sound->StopAttachedSound(sample);
    }
    CTCVillageMember* member;
    if (GetCreature()->GetInterface(&member, 0x23) && member->GetPVillage())
        member->GetPVillage()->BribedFrame = 0;
    Terminate();
}