#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefPointer.h"                          // CDefPointer<T> (forced-inline release)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"                  // ~CBaseIntelligentPointer 0x00A01C10
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                              // vtable 0x0125BE0C; ~CTCBase 0x00686830
class CThing;
class CHeroTitleDef;
#pragma pack(push, 1)
class CTCHero : public CTCBase {
public:
    bool WeaponsUsable;                                     // +0x0c
    bool WillUsable;                                        // +0x0d
    bool WeaponUseOverriddenByScripts;                      // +0x0e
    bool WillUseOverriddenByScripts;                        // +0x0f
    long Title;                                             // +0x10 EHeroTitle
    long HeroTitleObjectDef;                                // +0x14
    CDefPointer<const CHeroTitleDef> PHeroTitleSubDef;      // +0x18
    bool OnBoastingPodium;                                  // +0x1c
    CIntelligentPointer<CThing> LastWeaponEquipped;         // +0x1d
    unsigned char _pad_0x25[0x3];
    unsigned __int64 LastWeaponEquippedID;                  // +0x28
    CIntelligentPointer<CThing> PTeleportParticle;          // +0x30
};
#pragma pack(pop)

// Emission helper: destroying the object by name is what makes VC7.1 emit the out-of-line implicit ??1.
void DestroyOne(CTCHero* object)
{
    object->CTCHero::~CTCHero();
}
