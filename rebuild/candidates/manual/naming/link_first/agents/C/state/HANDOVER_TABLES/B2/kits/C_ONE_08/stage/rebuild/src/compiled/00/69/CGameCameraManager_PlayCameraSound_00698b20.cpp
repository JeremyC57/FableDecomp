// CGameCameraManager::PlayCameraSoundThroughObservedThing(const CCharString&) const in both PDBs; this row still has its landed name PlayCameraSound
// Leaf: ?PlayCameraSound@CGameCameraManager@@QAEXABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00698B20, length 36 bytes (48 with padding).
class CCharString;
class CThing;
class CBaseObject;
class CCameraManagerDef;

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

template <class T>
class CDefPointer { public:
    T* m_pDef;
    T* Get() const { return m_pDef; }
};

namespace { void __fastcall PlayCameraSoundThroughObservedThing(const CThing* thing, const CCameraManagerDef& def, const CCharString& sound); }   // 0x00698A30

class CGameCameraManager { public:
    unsigned char                         _00[0x100];
    CBaseIntelligentPointer               PObservedThing;   // +0x100 (CIntelligentPointer<CThingGameObject const>)
    unsigned char                         _108[0x2c];       // +0x108..+0x133
    CDefPointer<const CCameraManagerDef>  PDef;             // +0x134
    void PlayCameraSound(const CCharString& sound);
};

void CGameCameraManager::PlayCameraSound(const CCharString& sound)
{
    ::PlayCameraSoundThroughObservedThing((CThing*)PObservedThing.GetPItem(), *PDef.Get(), sound);
}
