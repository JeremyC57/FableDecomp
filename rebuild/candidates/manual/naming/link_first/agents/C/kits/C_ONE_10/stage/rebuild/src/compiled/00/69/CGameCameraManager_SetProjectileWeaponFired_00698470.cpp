// Leaf: ?SetProjectileWeaponFired@CGameCameraManager@@QAEXXZ
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
#define FABLE_RETAIL_NCAMERAMODES_CPROJECTILEWEAPON_SETSHOTFIRED_ONE
#include "engine/NCameraModes_CProjectileWeapon.h"
class CGameCameraManager { public:
    char pad[0x98];
    NCameraModes::CBase* inner;
    public: void SetProjectileWeaponFired();
};


void CGameCameraManager::SetProjectileWeaponFired()
{
    CGameCameraManager* manager = this;
    NCameraModes::CBase* p = manager->inner;
    int r = p->GetModeType();
    if (r == 0xf) {
        static_cast<NCameraModes::CProjectileWeapon*>(manager->inner)->SetShotFired();
    }
}