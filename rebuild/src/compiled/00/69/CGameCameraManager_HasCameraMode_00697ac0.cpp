// Leaf: ?HasCameraMode@CGameCameraManager@@QBE_NW4EMode@NCameraModes@@@Z
// Naming (N3 S1_SIG2): Ego_r + FableWin ?HasCameraMode@CGameCameraManager@@QBE_NW4EMode@NCameraModes@@@Z (const, NCameraModes::EMode).
namespace NCameraModes { enum EMode; }                   // MS forward enum
using NCameraModes::EMode;

class CCamera { public:
    virtual void slot0();
    virtual void slot1();
    virtual EMode GetCurrentMode();
};

class CGameCameraManager { public:
    char pad[0x98];
    CCamera* camera;
    bool HasCameraMode(EMode mode) const;
};

bool CGameCameraManager::HasCameraMode(EMode mode) const
{
    return this->camera->GetCurrentMode() == mode;
}