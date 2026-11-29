// CTCAssassinRush::FrameUpdate() -- per frame: on release finish the current action, play the cast sound and start the trail; while the trail delay runs keep the radial blur centred above the rusher, otherwise rush on; end the slow-down, and once the trail delay is over leave the exit modes, kill the trails and fade the blur; remove the rush component when everything has run out, and cancel when scheduled
// Leaf: FrameUpdate
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Retail 0x007AB190, 620 bytes, `ret`. Callees: CThingCreatureBase::FinishCurrentAction 0x00662650, LowerBound
// 0x0040F020, CCharString 0x0099EBF0 / dtor 0x0099EAE0, CTCSoundPlayer::PlayAttachedCriteria 0x0066BD00, CreateTrailingEffect
// 0x007A9FE0, CThing::GetPos 0x004C73D0, CTCBase::GetWorld 0x00686A70, the spell-effect interpolator's
// RadialBlurSetCenterWorldPos 0x006B8310 and fade-out 0x006B82E0 (world +0x18 -> +0x1964), RushForwards 0x007AAC50,
// RemoveBulletTimeSlowdown 0x004C6140 (world +0x68), SuspendAI 0x00833A10, CIntelligentPointer::GetPItem
// 0x00A01B50, CThing::Kill 0x004C9B80, CThing::RemoveTC 0x004C9840, CancelMove 0x007AA480.
// Layout: Ego_r.pdb CTCAssassinRush less 4 past the 12-byte retail vector: PDef +0x14, AssassinTrail +0x18,
// AssassinDisplacementTrail +0x20, TrailDelay +0x28, StartTrailDelay +0x2c, JustReleased +0x42, SlowTimeLength
// +0x44, RadialBlurFadeKey +0x98, ScheduleForCancel +0x9e, RushDelayFrameCount +0xa0, CompletedExitModes +0xa4;
// retail def blur height +0x44, blur fade time +0x4c; CThing state byte +0x10 (1 = player), interface 0xA7's mode +0x10.
#include "fable_compiler.h"
class CTCBase;
#include "engine/C3DVector.h"
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                     // 0x0099EAE0
};
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThingAICreature { public:
    void SuspendAI(bool suspend, void* suspender);   // 0x00833A10 (Ego_r.pdb CThingAICreature::SuspendAI)
};
class CThing { public:
    unsigned char _pad00[0x10];
    unsigned char State;                                // +0x10
    unsigned char _pad11[0x20 - 0x11];
    unsigned long m_presentBits[9];                     // +0x20
    CInterfaceMap m_interfaces;                         // +0x44
    unsigned char _pad54[0x3d];
    unsigned char m_stateFlags;                         // +0x91 (bit 0: dead)
    const C3DVector& GetPos() const;               // 0x004C73D0
    void Kill(bool immediately);                        // 0x004C9B80
    void RemoveTC(ETCInterfaceType interfaceType);                  // 0x004C9840
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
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
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
inline bool IS_THING_ALIVE(const CBaseIntelligentPointer& p)
{
    if (((CThing*)p.GetPItem()) != 0) {
        if (!(((CThing*)p.GetPItem())->m_stateFlags & 1))
            return true;
    }
    return false;
}
class CTCSoundPlayer { public:
    unsigned long PlayAttachedCriteria(CCharString const&a0, bool a1, bool a2, bool a3, long a4);   // 0x0066BD00 (Ego_r.pdb ?PlayAttachedCriteria@CTCSoundPlayer@@QAEKABVCCharString@@_N11J@Z)
};
struct CTCSound {                                       // interface 0x10
};
struct CTCExitMode {                                    // interface 0xA7
    unsigned char _pad00[0xc];
    bool          Active;                               // +0x0c
    long          Mode;                                 // +0x10
};
// NF201 (2026-11-20, q6437): the stand-in struct CEnvironmentSpellEffects for the interpolator is replaced by the shared
//   engine/CEnvironmentSpellEffectInterpolator.h: Ego_r.pdb 0x006F4280 + FableWin.pdb 0x0246CEA0
//   ?RadialBlurFadeOut@CEnvironmentSpellEffectInterpolator@@QAEXMPAX@Z (0x006B82E0) and both PDBs'
//   ?RadialBlurSetCenterWorldPos@CEnvironmentSpellEffectInterpolator@@QAEXPAXABVC3DVector@@@Z (0x006B8310); the HEAD-local
//   CEnvironment model keeps its token (in-place respelling of its +0x1964 member type).
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_BULLETTIME_PASS23
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_RADIALBLURFADEOUT
#include "engine/CEnvironmentSpellEffectInterpolator.h"
class CEnvironment { public:
    unsigned char _pad00[0x1964];
    CEnvironmentSpellEffectInterpolator* SpellEffects;  // +0x1964
};
class CBulletTimeManager { public:
    // NF108 (2026-11-19, q5099): Ego_r.pdb 0x004C8B80 + FableWin.pdb 0x01D28090 ?RemoveBulletTimeSlowdownMultiplier@CBulletTimeManager@@QAEXPAX@Z
    //   (the key is the caller's `this` as void*; was RemoveBulletTimeSlowdown(unsigned long)).
    void RemoveBulletTimeSlowdownMultiplier(void* key);   // 0x004C6140
};
class CWorld { public:
    unsigned char _pad00[0x18];
    CEnvironment* PEnvironment;                         // +0x18
    unsigned char _pad1c[0x68 - 0x1c];
    CBulletTimeManager* PBulletTimeManager;             // +0x68
    void RemoveBulletTimeSlowdownMultiplier(void* key) { PBulletTimeManager->RemoveBulletTimeSlowdownMultiplier(key); }
};
struct CAssassinRushDef {
    unsigned char _pad00[0x44];
    float         BlurHeight;                           // +0x44
    unsigned char _pad48[0x4c - 0x48];
    float         BlurFadeTime;                         // +0x4c
};
// NF483 class port (2026-11-28, route B / R482-1): the base is the shared CTCBase (its engine header under the landed define
// block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp), replacing this row's stand-in `CTCBase`; CTCAssassinRush stays the row's local
// retail-offset model, now derived from it, so its override is virtual (the Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

class CTCAssassinRush : public CTCBase {
    unsigned char _pad_0xc[0x14 - 0xc];   // NF483: the derived model's own bytes from sizeof(base)
 public:
    CAssassinRushDef*       PDef;                       // +0x14
    CBaseIntelligentPointer AssassinTrail;              // +0x18
    CBaseIntelligentPointer AssassinDisplacementTrail;  // +0x20
    long                    TrailDelay;                 // +0x28
    bool                    StartTrailDelay;            // +0x2c
    unsigned char           _pad2d[0x42 - 0x2d];
    bool                    JustReleased;               // +0x42
    long                    SlowTimeLength;             // +0x44
    unsigned char           _pad48[0x98 - 0x48];
    void*                   RadialBlurFadeKey;          // +0x98
    bool                    UseCollision;               // +0x9c
    bool                    IsZTargetting;              // +0x9d
    bool                    ScheduleForCancel;          // +0x9e
    bool                    FakeCollideWithSomething;   // +0x9f
    long                    RushDelayFrameCount;        // +0xa0
    bool                    CompletedExitModes;         // +0xa4
    private:
    void CreateTrailingEffect();
    public:
                        // 0x007A9FE0
    private:
    void RushForwards();
    public:
                                // 0x007AAC50
    void CancelMove();                                  // 0x007AA480
    void FrameUpdate();
};

// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x00662650 ?FinishCurrentAction@CThingCreatureBase@@QAEXXZ (was ?FinishCurrentAction@CThing@@QAEXXZ)
class CThingCreatureBase { public: void FinishCurrentAction(); };
void CTCAssassinRush::FrameUpdate()
{
    CThing* parent = ParentThing;
    if (JustReleased) {
        reinterpret_cast<CThingCreatureBase*>(parent)->FinishCurrentAction();
        CTCSound* sound;
        if (ParentThing->GetInterface(&sound, 0x10))
            ((CTCSoundPlayer*)sound)->PlayAttachedCriteria("HERO_ABILITY_ASSASSIN_RUSH_CAST", 1, 0, 0, -1);
        JustReleased = false;
        CreateTrailingEffect();
    } else if (StartTrailDelay) {
        --TrailDelay;
        C3DVector pos = parent->GetPos();
        CWorld* world = (&GetWorld());
        world->PEnvironment->SpellEffects->RadialBlurSetCenterWorldPos(RadialBlurFadeKey,
            C3DVector(pos.X, pos.Y, pos.Z + PDef->BlurHeight));
    } else {
        RushForwards();
    }
    if (SlowTimeLength > 0) {
        if (--SlowTimeLength <= 0)
            GetWorld().RemoveBulletTimeSlowdownMultiplier(this);
    }
    if (TrailDelay <= 0) {
        if (!CompletedExitModes) {
            CompletedExitModes = true;
            CTCExitMode* exitMode;
            if (parent->GetInterface(&exitMode, 0xa7)) {
                if (exitMode->Mode == 13) {
                    exitMode->Active = false;
                    exitMode->Mode = 0;
                }
            }
            if (parent->State == 1)
                ((CThingAICreature*)ParentThing)->SuspendAI(false, 0);
            else
                GetWorld().RemoveBulletTimeSlowdownMultiplier(this);
        }
        --RushDelayFrameCount;
        if (IS_THING_ALIVE(AssassinTrail))
            ((CThing*)AssassinTrail.GetPItem())->Kill(true);
        if (IS_THING_ALIVE(AssassinDisplacementTrail))
            ((CThing*)AssassinDisplacementTrail.GetPItem())->Kill(true);
        if (RadialBlurFadeKey) {
            CAssassinRushDef* def = PDef;
            CWorld* world = (&GetWorld());
            world->PEnvironment->SpellEffects->RadialBlurFadeOut(def->BlurFadeTime, RadialBlurFadeKey);
            RadialBlurFadeKey = 0;
        }
    }
    bool finished = parent->State == 1 || RushDelayFrameCount <= 0;
    if (SlowTimeLength <= 0 && TrailDelay <= 0 && finished)
        parent->RemoveTC((ETCInterfaceType)(0xa9));
    if (ScheduleForCancel)
        CancelMove();
}