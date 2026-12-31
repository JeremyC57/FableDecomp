import sys; sys.path.insert(0,'.')
from hd import new,hd; from ed import ed
S='w/06'
hd(S,'engine/CPlayer.h',('''class CPlayer {
#endif
public:
''','''class CPlayer {
#endif
public:
#ifdef FABLE_RETAIL_CPLAYER_GETFREECAMERA
    // Opt-in (row 0x00487180): ?GetFreeCamera@CPlayer@@QBE?AVCCamera@@M@Z (Ego_r.pdb, FableWin.pdb, Ego_d.pdb). Declaration only.
    class CCamera GetFreeCamera(float t) const;                  // 0x00487180
#endif
#ifdef FABLE_RETAIL_CPLAYER_SETCONTROLLEDCREATURE
    // Opt-in (rows 0x00487CF0 and 0x0048A070): ?SetControlledCreature@CPlayer@@QAEXPAVCThingPlayerCreature@@@Z (all three PDBs). Declaration only.
    void SetControlledCreature(class CThingPlayerCreature* creature);   // 0x00487CF0
#endif
#ifdef FABLE_RETAIL_CPLAYER_INITCHARACTERAS
    // Opt-in (row 0x0048A070): ?InitCharacterAs@CPlayer@@QAEXABVCCharString@@@Z and the private ?CreateCharacter@CPlayer@@AAE_NABVCCharString@@@Z
    // (all three PDBs). Declarations only.
    void InitCharacterAs(const class CCharString& characterDefName);    // 0x0048A070
private:
    bool CreateCharacter(const class CCharString& characterDefName);    // 0x00489D40
public:
#endif
#ifdef FABLE_RETAIL_CPLAYER_LOADPLAYERCHARACTERFROMGAMESTATE
    // Opt-in (row 0x00487C20): ?LoadPlayerCharacterFromGameState@CPlayer@@AAE_NABVCPlayerSave@NPlayerManager@@@Z (all three PDBs; private).
private:
    bool LoadPlayerCharacterFromGameState(const NPlayerManager::CPlayerSave& save);   // 0x00487C20
public:
#endif
'''),('''#pragma pack(push, 1)
#ifdef FABLE_RETAIL_PLAYER
class CPlayer : public''','''#ifdef FABLE_RETAIL_CPLAYER_LOADPLAYERCHARACTERFROMGAMESTATE
namespace NPlayerManager { class CPlayerSave; }
#endif
#pragma pack(push, 1)
#ifdef FABLE_RETAIL_PLAYER
class CPlayer : public'''),base='head')

V='// Typed views of the header\'s opaque members, for the function below.\n'
ed(S,'00487180',('?GetFreeCamera@CPlayer_Methods@@','?GetFreeCamera@CPlayer@@'),('#include "engine/CPlayer.h"','#define FABLE_RETAIL_CPLAYER_GETFREECAMERA\n#include "engine/CPlayer.h"'),
('struct CPlayer_Methods : CPlayer {\n',V+'struct CPlayer_Methods : CPlayer {\n'),('    CCamera GetFreeCamera(float t) const;\n};\n','};\n'),
('CCamera CPlayer_Methods::GetFreeCamera(float t) const\n{\n','CCamera CPlayer::GetFreeCamera(float t) const\n{\n    const CPlayer_Methods* self = static_cast<const CPlayer_Methods*>(this);\n'),
('(FreeCam()','(self->FreeCam()'),('- OldCam()','- self->OldCam()'),('+ OldCam()','+ self->OldCam()'),(', FreeCam()',', self->FreeCam()'))
ed(S,'00487c20',('?LoadPlayerCharacterFromGameState@CPlayer_Methods@@QAE_NABUCPlayerSave@@@Z','?LoadPlayerCharacterFromGameState@CPlayer@@AAE_NABVCPlayerSave@NPlayerManager@@@Z'),
('#include "engine/CPlayer.h"','#define FABLE_RETAIL_CPLAYER_LOADPLAYERCHARACTERFROMGAMESTATE\n#include "engine/CPlayer.h"'),
('struct CPlayerSave {\n','namespace NPlayerManager {\nclass CPlayerSave {                                         // Ego_r.pdb NPlayerManager::CPlayerSave\npublic:\n'),
('    CCharString      RegionName;                            // +0x08\n};\n','    CCharString      RegionName;                            // +0x08\n};\n}\n'),
('struct CPlayer_Methods : CPlayer {\n',V+'struct CPlayer_Methods : CPlayer {\n'),('    bool LoadPlayerCharacterFromGameState(const CPlayerSave& save);\n};\n','};\n'),
('bool CPlayer_Methods::LoadPlayerCharacterFromGameState(const CPlayerSave& save)\n{\n','bool CPlayer::LoadPlayerCharacterFromGameState(const NPlayerManager::CPlayerSave& save)\n{\n    CPlayer_Methods* self = static_cast<CPlayer_Methods*>(this);\n'),
(' GetWorld()->',' self->GetWorld()->'),('            PlayerCharacterPointer()','            self->PlayerCharacterPointer()'))
ed(S,'00487cf0',('?SetControlledCreature@CPlayer_Methods@@','?SetControlledCreature@CPlayer@@'),('#include "engine/CPlayer.h"','#define FABLE_RETAIL_CPLAYER_SETCONTROLLEDCREATURE\n#include "engine/CPlayer.h"'),
("""class CView3D;
class CView3DThirdPerson {                                  // 0x9C bytes
public:
    CView3DThirdPerson();                                   // 0x0069E940
    unsigned char _data[0x9C];
};
class CDisplayViewManager { public:
    void SetView(CView3DThirdPerson* view);                 // 0x00640050
};
""","""namespace NDisplayView {
class CViewBase { };
class CView3DThirdPerson : public CViewBase {               // 0x9C bytes
public:
    CView3DThirdPerson();                                   // 0x0069E940
    unsigned char _data[0x9C];
};
}
#define FABLE_RETAIL_CDISPLAYVIEWMANAGER_SETVIEW
#include "engine/CDisplayViewManager.h"                     // SetView 0x00640050
"""),('struct CPlayer_Methods : CPlayer {\n',V+'struct CPlayer_Methods : CPlayer {\n'),('    void SetControlledCreature(CThingPlayerCreature* creature);\n};\n','};\n'),
('void CPlayer_Methods::SetControlledCreature(CThingPlayerCreature* creature)\n{\n','void CPlayer::SetControlledCreature(CThingPlayerCreature* creature)\n{\n    CPlayer_Methods* self = static_cast<CPlayer_Methods*>(this);\n'),
('    PlayerCharacterPointer() =','    self->PlayerCharacterPointer() ='),('    ControlledCreaturePointer() =','    self->ControlledCreaturePointer() ='),('new CView3DThirdPerson)','new NDisplayView::CView3DThirdPerson)'))
ed(S,'0048a070',('#include "engine/CPlayer.h"','#define FABLE_RETAIL_CPLAYER_SETCONTROLLEDCREATURE\n#define FABLE_RETAIL_CPLAYER_INITCHARACTERAS\n#include "engine/CPlayer.h"'),
('through the CPlayer_Methods carrier','with typed views of the two intelligent pointers'),
('struct CPlayer_Methods : CPlayer {\n','class CThingPlayerCreature;\n'+V+'struct CPlayer_Methods : CPlayer {\n'),
("""    bool CreateCharacter(const CCharString& defName);  // 0x00489D40
    void SetControlledCreature(CThing* creature);      // 0x00487CF0
    void InitCharacterAs(const CCharString& defName);
};
""","};\n"),('void CPlayer_Methods::InitCharacterAs(const CCharString& defName)\n{\n','void CPlayer::InitCharacterAs(const CCharString& defName)\n{\n    CPlayer_Methods* self = static_cast<CPlayer_Methods*>(this);\n'),
('SetControlledCreature(PlayerCharacterPtr().GetPItem())','SetControlledCreature(reinterpret_cast<CThingPlayerCreature*>(self->PlayerCharacterPtr().GetPItem()))'),('(PlayerCharacterPtr()','(self->PlayerCharacterPtr()'),('|| PlayerCharacterPtr()','|| self->PlayerCharacterPtr()'),('*PlayerCharacterPtr()','*self->PlayerCharacterPtr()'))
