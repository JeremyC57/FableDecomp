// CTCTavernGameCoinGolf::EnterGame() -- coin-base EnterGame, score cleared, camera reset to distance 1 / pitch 0.1275 / yaw 0, the camera manager switched to the orbit-game mode, then course 0 enabled
// Leaf: ?EnterGame@CTCTavernGameCoinGolf
// Retail: Fable.exe @ 0x007D34A0, 99 bytes; CTCTavernGameCoinGolf vtable 0x0126F49C slot 29 (EnterGame; the catalog's
//         "vfunc_29", cf. CTCTavernGameCardSorting slot 29 = EnterGame 0x007D4E30).
// Callees: CTCTavernGameCoinBase::EnterGame() 0x008EF390 (non-virtual base call); CTCBase::GetWorld() 0x00686A70 (manifest
//          "CViewBase::GetDisplayEngine" is propagated); the world's +0x34 object's virtual slot 9 (+0x24, bool
//          GetCameraManager(CGameCameraManager**)); CGameCameraManager::PushOrbitGame() 0x00699A50 (NFB13 run cam2: Ego_r + FableWin
//          ?PushOrbitGame@CGameCameraManager@@QAEXXZ; was bound as PushLookAround, which is 0x00699970);
//          CTCTavernGameCoinGolf::EnableCourse(long) 0x007D2CC0.
// Layout: retail = Ego_r.pdb minus 0x18: ZAngle +0x148, XAngle +0x14c, CameraDistance +0x150; CTCTavernGame::Score +0x2c
//         (PDB +0x34).
// Shape: as CTCTavernGameCoinGolf::LeaveGame 0x007D4A90: the out pointer is zero-initialised and the getter's result tested;
//        the world's +0x34 object comes through an inline accessor.
class CGameCameraManager { public:
    void PushOrbitGame();                           // 0x00699A50
};

struct CCameraManagerSource {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual bool GetCameraManager(CGameCameraManager** camera);     // slot 9 (+0x24)
};

class CWorld { public:
    unsigned char _pad[0x34];
    CCameraManagerSource* m_pCameraSource;          // +0x34
    CCameraManagerSource* GetCameraSource() { return m_pCameraSource; }
};

class CTCBase
{
public:
    virtual ~CTCBase();         // 0x00686830 (polymorphic root: the vptr at +0x00; NF159)
protected:
    CWorld& GetWorld() const;   // 0x00686A70
};
class CTCTavernGame : public CTCBase
{
public:
};

struct CTCTavernGameCoinBase : public CTCTavernGame {
    // NF159 (q5079 family with 0x007CF530, no new split at 0x008EF390): Ego_r.pdb / FableWin.pdb ?EnterGame@CTCTavernGameCoinBase@@UAEXXZ
    //   (virtual: CTCTavernGame slot 29; the qualified call below stays non-virtual); was QAE. The vptr (CTCBase's, now declared with
    //   its virtual destructor) is the +0x00 word the pad used to cover, so the pad is 4 shorter; CoinGolf's EnterGame overrides it (UAE).
    virtual void EnterGame();                       // 0x008EF390
    unsigned char _pad[0x28];
    float Score;                                    // +0x2c (CTCTavernGame)
    unsigned char _pad_0x30[0x118];
};

class CTCTavernGameCoinGolf : public CTCTavernGameCoinBase { public:
    float ZAngle;                                   // +0x148
    float XAngle;                                   // +0x14c
    float CameraDistance;                           // +0x150
    void EnableCourse(long course);                 // 0x007D2CC0
    virtual void EnterGame();
};

void CTCTavernGameCoinGolf::EnterGame()
{
    CTCTavernGameCoinBase::EnterGame();
    Score = 0.0f;
    CameraDistance = 1.0f;
    XAngle = 0.1275f;
    ZAngle = 0.0f;
    CGameCameraManager* camera = 0;
    if (GetWorld().GetCameraSource()->GetCameraManager(&camera))
        camera->PushOrbitGame();
    EnableCourse(0);
}