// CTCHeroOnlineScoreboard::AbortWithMessage(const CCharString& textSymbol) -- looks the symbol up in the engine text bank, shows the text, clears the scoreboard data, sets ScoreboardState 0 / TaskState 100 and closes the HTTP connection when one is open
// Leaf: ?AbortWithMessage@CTCHeroOnlineScoreboard@@QAEXABVCCharString@@@Z
// Naming wave 31 (family hos): ClearScoreboard 0x00562E10 is private in both PDBs (?ClearScoreboard@CTCHeroOnlineScoreboard@@AAEXXZ, the chunk 702 own
//   row; was the public QAE spelling); the bare Leaf "AbortWithMessage" is the emitted symbol ?AbortWithMessage@CTCHeroOnlineScoreboard@@QAEXABVCCharString@@@Z (descriptive name; in neither PDB)
// Naming wave 18: the global stand-in g_pEngineGlobals_013b86a0 (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00563410, length 95 bytes (`ret 4`).
// Callees: CDataBank::GetTextBySymbol @ 0x009C95E0 (by value through the hidden result pointer; the
//          text bank is +0x14 of the engine globals @ 0x013B86A0), the message display @ 0x0055EF00
//          (on `this`, takes const CWideString&; manifest label "OnOkClicked"),
//          CTCHeroOnlineScoreboard::ClearScoreboard() @ 0x00562E10, LHNetworkLib::LHHttp2::Close()
//          @ 0x00840070, CWideString::~CWideString() @ 0x0099B510; the safe-bool test names
//          scoped_ptr<LHHttp2>::get @ 0x00564B80 (`mov eax,[ecx] ; ret`).
// Identity: the manifest label "CParticleEffect::~CParticleEffect" is propagated; eight callers in
// the scoreboard's download handlers (0x005645BB..0x0056480B) pass a CCharString symbol and destroy
// it afterwards. The name is descriptive. Layout as 0x00562E70 (PHttp +0x0c, ScoreboardState
// +0x50, TaskState +0x54).
// Header port (agent DEF72, 2026-12-09, run lhmod; DEF71 DEBT 00840070 00563410): every row-local model is gone (CCharString / CWideString,
//   CDataBank, CMainGameComponent, LHHttp2, the class and the made-up CHttpScopedPtr). PHttp is boost::scoped_ptr<LHNetworkLib::LHHttp2>
//   (engine/CTCHeroOnlineScoreboard.h _NETWORK; boost/scoped_ptr.h _BOOL), so the safe-bool target 0x00564B80 is referenced as
//   ?get@?$scoped_ptr@VLHHttp2@LHNetworkLib@@@boost@@QBEPAVLHHttp2@LHNetworkLib@@XZ (the template's own spelling, the form of the landed
//   0x009C1220 scoped_ptr<CRenderManager>::get; no PDB names this instance), was the made-up ?get@CHttpScopedPtr@@QBEPAVLHHttp2@LHNetworkLib@@XZ.
//   The text bank is read through CMainGameComponent::GetTextBank() (FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK). The member is declared by
//   the new add-only opt-in FABLE_RETAIL_CTCHEROONLINESCOREBOARD_ABORTWITHMESSAGE. Self and bytes unchanged.
// Shape: the engine-globals pointer is loaded first; the CWideString result is homed in the dead
// `textSymbol` argument slot (`lea ecx,[esp+0Ch]` at the call, `[esp+4]` for its destructor); the
// `if (PHttp)` is boost's safe bool (`neg ; sbb ; test edx,offset get` -- a single-inheritance
// pointer to member), the held pointer is loaded once for both the test and `PHttp->Close()`.

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_NETWORK
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_CLEARSCOREBOARD
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_ABORTWITHMESSAGE
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SCOREBOARD
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_BOOL
#define FABLE_RETAIL_LHHTTP2
#define FABLE_RETAIL_LHHTTP2_DTOR
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#include "fable_compiler.h"
#include "engine/CTCHeroOnlineScoreboard.h"
#include "engine/CMainGameComponent.h"
#include "engine/NGameText_CDataBank.h"

void CTCHeroOnlineScoreboard::AbortWithMessage(const CCharString& textSymbol)
{
    CWideString text = CMainGameComponent::Get()->GetTextBank().GetTextBySymbol(textSymbol);
    DisplayErrorMessage(text);
    ClearScoreboard();
    ScoreboardState = 0;
    TaskState = 100;
    if (PHttp)
        PHttp->Close();
}