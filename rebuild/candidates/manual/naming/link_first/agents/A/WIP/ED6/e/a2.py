import sys; sys.path.insert(0,'.')
from hd import new; from ed import ed
S='w/06'
new(S,'0049d9b0','''// CWorld::GetSampleBank() const: the sample bank of the main game component
// Leaf: ?GetSampleBank@CWorld@@QBEAAVCASoundBank@@XZ
#define FABLE_RETAIL_CWORLD_GETSAMPLEBANK
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SAMPLEBANK_WORLDSEED
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
CASoundBank& CWorld::GetSampleBank() const
{
    return Component->GetSampleBank();
}
''')
new(S,'00434dd0','''// CDisplayEngine::ChangeMaxTextureSize(long): empty in retail
// Leaf: ?ChangeMaxTextureSize@CDisplayEngine@@QAEXJ@Z
#define FABLE_RETAIL_CDISPLAYENGINE_DISPLAYCHANGES
#include "engine/CDisplayEngine.h"
void CDisplayEngine::ChangeMaxTextureSize(long) { }
''')
new(S,'0049d820','''// CWorld::ChangeResolution(unsigned long, unsigned long, unsigned long): empty in retail
// Leaf: ?ChangeResolution@CWorld@@QAEXKKK@Z
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_DISPLAYCHANGES
#include "engine/CWorld.h"
void CWorld::ChangeResolution(unsigned long, unsigned long, unsigned long) { }
''')
new(S,'0049d840','''// CWorld::ChangeMaxTextureSize(long): empty in retail
// Leaf: ?ChangeMaxTextureSize@CWorld@@QAEXJ@Z
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_DISPLAYCHANGES
#include "engine/CWorld.h"
void CWorld::ChangeMaxTextureSize(long) { }
''')
ed(S,'00416365',('''class CWorld {
public:
    void PostChangeResolution(unsigned long width, unsigned long height, unsigned long depth);   // 0x0049D820
''','''class CWorld {
public:
    void ChangeResolution(unsigned long width, unsigned long height, unsigned long depth);   // 0x0049D820
'''),('PWorld->PostChangeResolution','PWorld->ChangeResolution'),("then to the world's handler (0x0049D820, an empty `ret 0Ch`; name descriptive) on PWorld (+0x24)","then to CWorld::ChangeResolution (0x0049D820, an empty `ret 0Ch`; Ego_r.pdb / FableWin.pdb) on PWorld (+0x24)"))
ed(S,'004179ee',('#pragma optimize("y", off)\n#pragma optimize("s", on)\n','#define FABLE_RETAIL_CDISPLAYENGINE_DISPLAYCHANGES\n#include "engine/CDisplayEngine.h"\n#define FABLE_RETAIL_CWORLD\n#define FABLE_RETAIL_CWORLD_DISPLAYCHANGES\n#include "engine/CWorld.h"\n#pragma optimize("y", off)\n#pragma optimize("s", on)\n'),
('struct CDisplayCaps {','struct CDisplayCaps {                             // a view of CRenderManager: CRenderManagerCore::D3DDeviceCaps (+0x3a58, _D3DCAPS9)'),
('''    long          MaxTextureHeight;                // +0x3ab0
    long          MaxTextureWidth;                 // +0x3ab4''','''    long          MaxTextureWidth;                 // +0x3ab0
    long          MaxTextureHeight;                // +0x3ab4'''),
('extern CDisplayCaps* g_pDisplayCaps;  ','class CRenderManager;\nextern CRenderManager* GPRenderManager;'),
('extern unsigned long g_MaxTextureWidth; ','extern unsigned long GMaxTextureHeight; '),('extern unsigned long g_MaxTextureHeight; ','extern unsigned long GMaxTextureWidth;  '),
('struct CTextureOwnerA { void SetMaxTextureSize(long size); };   // 0x00434DD0\n',''),('struct CTextureOwnerB { void SetMaxTextureSize(long size); };   // 0x0049D840\n',''),
('CTextureOwnerB* PWorld;        ','CWorld*         PWorld;        '),('CTextureOwnerA* PDisplayEngine;','CDisplayEngine* PDisplayEngine;'),
('g_MaxTextureWidth = Min<unsigned long>(size, g_pDisplayCaps->MaxTextureWidth);','GMaxTextureHeight = Min<unsigned long>(size, ((CDisplayCaps*)GPRenderManager)->MaxTextureHeight);'),
('g_MaxTextureHeight = Min<unsigned long>(size, g_pDisplayCaps->MaxTextureHeight);','GMaxTextureWidth = Min<unsigned long>(size, ((CDisplayCaps*)GPRenderManager)->MaxTextureWidth);'),
('PDisplayEngine->SetMaxTextureSize','PDisplayEngine->ChangeMaxTextureSize'),('PWorld->SetMaxTextureSize','PWorld->ChangeMaxTextureSize'),
('(unlabelled `$E2` in the manifest). Globals: the display caps object 0x013B8384 (+0x3ab4 width limit, +0x3ab0 height limit)','(both empty in retail). Globals: the render manager 0x013B8384 (its D3DCAPS9: +0x3ab0 width limit, +0x3ab4 height limit)'),
('clamped maxima 0x013B7D60 (width) and 0x013B7D64 (height)','clamped maxima 0x013B7D60 (height) and 0x013B7D64 (width)'))
ed(S,'0041674a',('g_b13B860C','GRenderOnlyWhenRecordingMovie'),('g_b13B8629','GRecordMovie'),('0x013B860C,\n// 0x013B8629, 0x013B8688 are unnamed globals','0x013B860C and\n// 0x013B8629 have their Ego_d.pdb names, 0x013B8688 is unnamed'))
ed(S,'00413120',('// CGameInitialiser::SetupProgressDisplay()','// CGame::Initialise()'),('?SetupProgressDisplay@CGameInitialiser@@QAE_NXZ','?Initialise@CGame@@QAE_NXZ'),
("a CInitBaseClass subclass\n//   with a dword at +8 and a byte at +0x20C that this step clears. The class name CGameInitialiser is descriptive.","the CGame object GGame;\n//   the step clears CurrentGameComponent (+8) and Quit (+0x20C)."),
('#define FABLE_RETAIL_CINITBASECLASS_INITIALISE\n','#define FABLE_RETAIL_CINITBASECLASS_INITIALISE\n#define FABLE_RETAIL_CGAME_CORE_PASS23\n#define FABLE_RETAIL_CGAME_INITIALISE\n'),
('#include "engine/CInitBaseClass.h"\n','#include "engine/CGame.h"\n'),
('''struct CGameInitialiser : CInitBaseClass {
    unsigned long m_startupValue;                 // +8
    unsigned char _pad0c[0x200];
    unsigned char m_startupFlag;                  // +0x20C
    bool SetupProgressDisplay();
};

''',''),('bool CGameInitialiser::SetupProgressDisplay()','bool CGame::Initialise()'),('if (Initialise()) {','if (CInitBaseClass::Initialise()) {'),('m_startupFlag = 0','Quit = false'),('m_startupValue = 0','CurrentGameComponent = 0'))
ed(S,'004022b0',('#include "fable_boot.h"\n','#include "fable_boot.h"\n#define FABLE_RETAIL_CGAME_CORE_PASS23\n#define FABLE_RETAIL_CGAME_INITIALISE\n#include "engine/CGame.h"\n'),
('extern FableDisplayPrimitive* g_FableDisplayPrimitive_013B8384;','class CRenderManager;\nextern CRenderManager* GPRenderManager;                 // 0x013B8384 (its D3DCAPS9 through the view FableDisplayPrimitive)'),
('    g_FableDisplayPrimitive_013B8384 =\n        GPDisplayManager->displayPrimitive08;','    GPRenderManager =\n        (CRenderManager*)GPDisplayManager->displayPrimitive08;'),
('        g_FableDisplayPrimitive_013B8384;','        (FableDisplayPrimitive*)GPRenderManager;'),
('extern fable_u32 g_FableTextureBitDepth_013B7D68;','extern unsigned long GTextureBitDepth;                  // 0x013B7D68'),('g_FableTextureBitDepth_013B7D68','GTextureBitDepth'),
('extern fable_u32 g_FableDisplayWidth_013B7D64;','extern unsigned long GMaxTextureWidth;                  // 0x013B7D64'),('extern fable_u32 g_FableDisplayHeight_013B7D60;','extern unsigned long GMaxTextureHeight;                 // 0x013B7D60'),
('g_FableDisplayWidth_013B7D64','GMaxTextureWidth'),('g_FableDisplayHeight_013B7D60','GMaxTextureHeight'),
('''// The CGame object (Ego_r / FableWin dynamic initializer 'GGame'); the fable_boot.h callee view of 0x00413120 takes it as
// GFInitialiseState (its identity, probably CGame::Initialise, is not settled: naming wave 13 DEFERRED).
class CGame;
''',"// The CGame object (Ego_r / FableWin dynamic initializer 'GGame'); CGame::Initialise 0x00413120 sets the loading progress display up.\n"),
('''    if (GFInitialise_SetupProgressDisplay(
            (GFInitialiseState*)&GGame) == 1)
''','''    if (GGame.Initialise() == 1)
'''),('GFGetBuildNumber2 0x00401F30, GFInitialise_SetupProgressDisplay.','GFGetBuildNumber2 0x00401F30, CGame::Initialise 0x00413120.'))
