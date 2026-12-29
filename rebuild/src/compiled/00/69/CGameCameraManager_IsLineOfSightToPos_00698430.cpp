// CGameCameraManager::IsLineOfSightToPos(const C3DVector& pos) const -- whether the line from the current camera mode's position to pos is free, creatures not counted
// Leaf: ?IsLineOfSightToPos@CGameCameraManager@@UBE_NABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00698430, length 56 bytes.
// Callees: NCameraModes::CTools::IsLineOfSight 0x00877C40 (8 arguments, `ret 20h`) on CamTools (+0x78).
// Shape: the mode's position (+0x54) is a named reference, so the mode pointer is read first; hit position, hit normal and distance are out values that are not used.
#define FABLE_RETAIL_CGAMECAMERAMANAGER_FULL
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCAMERA_CTORS
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_CTOR
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_PASS22_LOS
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_GETPOSITION_INLINE
#define FABLE_RETAIL_C3DVECTOR
#include "engine/CGameCameraManager.h"
#include "engine/NCameraModes_CBase.h"

bool CGameCameraManager::IsLineOfSightToPos(const C3DVector& pos) const
{
    const C3DVector& camera_pos = CurrentMode->GetPosition();
    C3DVector hitPos;
    C3DVector hitNormal;
    float distance;
    const CThing* hitThing;
    return CamTools.IsLineOfSight(camera_pos, pos, hitPos, hitNormal, distance, &hitThing, NCameraModes::CTools::TEST_ALL_BUT_CREATURES, true);
}
