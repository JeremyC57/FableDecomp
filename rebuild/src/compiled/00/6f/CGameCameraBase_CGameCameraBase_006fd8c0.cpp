// CGameCameraBase::CGameCameraBase(CWorld&) and ~CGameCameraBase() -- the camera behind the hero: start values of the angles and the two empty lists
// Leaf: ??0CGameCameraBase@@QAE@AAVCWorld@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006FD8C0 (constructor), 0x006FD9F0 (destructor) and 0x006FE780 (deleting destructor, slot 24 of the class table 0x01264A8C,
// with the destructor expanded; RTTI: CGameCameraBase : CAIGameCameraBase). The rows of the other two addresses include this file.
// Names: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Callees: CCamera::CCamera 0x00A0C130, malloc 0x00BFEA0E (the end nodes of the two lists), the destructor of the list base
// 0x0048CA60, _ftol2 for the product with 1.5. Data: CMainGameComponent::ConstantFPS 0x01375550.
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_CTOR
#define FABLE_RETAIL_CCAMERA_CTORS
#define FABLE_RETAIL_CGAMECAMERABASE_RENDER
#define FABLE_RETAIL_CGAMECAMERABASE_CTOR
#define FABLE_RETAIL_CGAMECAMERABASE_DTOR
#define FABLE_RETAIL_CGAMECAMERABASE_RTTI_DECLS
#include "engine/CMainGameComponent.h"
#include "engine/CGameCameraBase.h"

CGameCameraBase::CGameCameraBase(CWorld& world)
    : InternalCam(C3DVector(0.0f, 0.0f, 0.0f), C3DVector(1.0f, 1.0f, 1.0f), C3DVector(0.0f, 0.0f, 1.0f), 0.19444f, 0.0f)
    , World(world)
    , Theta(0.2f)
    , Phi(1.25f)
    , Rad(10.0f)
    , ThetaFixed(0.2f)
    , RadFixed(10.0f)
    , ActAsFixedCam(false)
    , GoingIntoBuilding(false)
    , TriggerFrame((long)(CMainGameComponent::GetConstantFPS() * 1.5f))
    , BuildingUID(0)
    , PhiChanger(0.1f)
{
}

CGameCameraBase::~CGameCameraBase()
{
}
