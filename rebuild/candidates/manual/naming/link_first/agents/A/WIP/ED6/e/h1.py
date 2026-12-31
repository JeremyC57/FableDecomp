import sys; sys.path.insert(0,'.')
from hd import hd
S='w/06'
hd(S,'engine/CUserProfileManager.h',
('''#ifdef FABLE_RETAIL_CUSERPROFILEMANAGER_PASSIVEINPUTS
#include "engine/CActionInputControl.h"
''','''#ifdef FABLE_RETAIL_CUSERPROFILEMANAGER_OPTIONVALUES
#include "fable_string.h"
#include "engine/CDisplayModeDesc.h"
#include "stlport/fable_containers.h"
#endif
#ifdef FABLE_RETAIL_CUSERPROFILEMANAGER_PASSIVEINPUTS
#include "engine/CActionInputControl.h"
'''),
('''#ifdef FABLE_RETAIL_CUSERPROFILEMANAGER_SCOREBOARD
    // Nested''','''#ifdef FABLE_RETAIL_CUSERPROFILEMANAGER_DIRECTORYNAME
    // Opt-in (row 0x0049D4B0): all three PDBs. Declaration only: no layout change.
    CWideString GetDirectoryNameFromProfileName() const;                 // 0x004071C0
#endif
#ifdef FABLE_RETAIL_CUSERPROFILEMANAGER_OPTIONVALUES
    // Opt-in (rows 0x00406880 0x00407360 0x00408360): the members up to the new-profile copies, Ego_r.pdb names. Retail offsets = Ego_r.pdb up
    // to the first vector, then 4 less for each vector before the member (12-byte STLport vectors, a 40-byte deque). Not together with another switch of this header that lays out members.
protected:
    void ApplyValues();                                                  // 0x00407370
    unsigned char _pad_ov_0x00[0x08];                                    // vptr, CBaseClass
    CWideString ProfileName;                                             // +0x08
    bool UseNewProfileValues;                                            // +0x0c
    bool SubtitlingEnabled;                                              // +0x0d
    bool VibrationEnabled;                                               // +0x0e
    bool CameraXYInverted, CameraYZInverted;                             // +0x0f
    bool CameraFPBowXYInverted, CameraFPBowYZInverted;                   // +0x11
    bool CameraPCBowXYInverted, CameraPCBowYZInverted;                   // +0x13
    bool CameraPCViewHeroXYInverted, CameraPCViewHeroYZInverted;         // +0x15
    bool TutorialSystemEnabled;                                          // +0x17
    bool GuildMasterEnabled;                                             // +0x18
    bool HUDTooltipEnabled;                                              // +0x19
    float Gamma;                                                         // +0x1c
    float HUDAlpha;                                                      // +0x20
    float SoundVolume, MusicVolume, DialogueVolume;                      // +0x24
    bool UsingHeadPhones;                                                // +0x30
    bool SoundsMuted;                                                    // +0x31
    bool ShowingBuddyNames;                                              // +0x32
    bool ApplyVideoValuesOnLoad;                                         // +0x33
    bool DisplayDialogOnOptionsChanged;                                  // +0x34
    unsigned long Antialiasing;                                          // +0x38
    float TextureDetail, ShadowDetail, MeshDetail;                       // +0x3c
    unsigned long Resolution, RefreshRate;                               // +0x48
    bool VerticalSyncEnabled, StereoReversed;                            // +0x50
    unsigned long AssignedInputsPassive[3], AssignedInputsAggressive[3]; // +0x54 two vector<CActionInputControl>
    bool ShowTargetingStatus;                                            // +0x6c
    float EffectsDetail;                                                 // +0x70
    unsigned long ScreenAspectRatio;                                     // +0x74
    bool NewProfileToUseWASD;                                            // +0x78
    bool CameraResetting;                                                // +0x79
    float CameraSensitivity;                                             // +0x7c
    std::vector<CDisplayModeDesc> DisplayModes;                          // +0x80
    unsigned long GivenTutorialCategories[3];                            // +0x8c vector<ETutorialCategory>
    unsigned long PendingTutorialCategories[10];                         // +0x98 queue<ETutorialCategory>
    std::vector<CWideString> SaveGameNames;                              // +0xc0
public:
#endif
#ifdef FABLE_RETAIL_CUSERPROFILEMANAGER_SCOREBOARD
    // Nested'''),base='head')
hd(S,'engine/CWorld.h',
('''};
FABLE_STATIC_ASSERT_AT(536, sizeof(CWorld) == 0x198);''','''#ifdef FABLE_RETAIL_CWORLD_GETSAMPLEBANK
    // Opt-in (row 0x0049D9B0): Ego_r.pdb / FableWin.pdb. Declaration only: no layout change.
public:
    class CASoundBank& GetSampleBank() const;   // 0x0049D9B0
#endif
#ifdef FABLE_RETAIL_CWORLD_DISPLAYCHANGES
    // Opt-in (rows 0x0049D820 0x0049D840 and their callers 0x00416365 0x004179EE): Ego_r.pdb / FableWin.pdb. Declarations only: no layout change.
public:
    void ChangeResolution(unsigned long width, unsigned long height, unsigned long colour_depth);   // 0x0049D820
    void ChangeMaxTextureSize(long size);                                // 0x0049D840
#endif
};
FABLE_STATIC_ASSERT_AT(536, sizeof(CWorld) == 0x198);'''),base='head')
hd(S,'engine/CGame.h',
('''#ifdef FABLE_RETAIL_CGAME_UNINITIALISE
''','''#ifdef FABLE_RETAIL_CGAME_INITIALISE
    // Opt-in (row 0x00413120 and its caller 0x004022B0): Ego_r.pdb / FableWin.pdb. Declaration only.
    bool Initialise();                                                   // 0x00413120
#endif
#ifdef FABLE_RETAIL_CGAME_UNINITIALISE
'''),base='head')
hd(S,'engine/CDisplayEngine.h',
('''#ifdef FABLE_RETAIL_CDISPLAYENGINE_SETGAMMARAMP
''','''#ifdef FABLE_RETAIL_CDISPLAYENGINE_DISPLAYCHANGES
    // Opt-in (row 0x00434DD0 and its caller 0x004179EE): Ego_r.pdb / FableWin.pdb. Declaration only: no layout change.
    void ChangeMaxTextureSize(long size);                                // 0x00434DD0
#endif
#ifdef FABLE_RETAIL_CDISPLAYENGINE_GETSCREENFADEOUTALPHA
    // Opt-in (row 0x004364C0): ?GetScreenFadeOutAlpha@CDisplayEngine@@QBEEXZ (all three PDBs). Declaration only: no layout change.
    unsigned char GetScreenFadeOutAlpha() const;                         // 0x004364C0
#endif
#ifdef FABLE_RETAIL_CDISPLAYENGINE_SETGAMMARAMP
'''),base='head')
