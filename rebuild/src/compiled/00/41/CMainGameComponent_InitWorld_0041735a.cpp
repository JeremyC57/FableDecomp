// Literal (NF415, 2026-11-25): was the bare integer 0x122eea4 (the retail VA of "Init World Init"); now the literal is spelled, cast to the
//   stand-in's existing int parameter so no callee or table line changes (the callee port is T3). Retail 0x0122EEA4: 49 6E 69 74 20 57 6F 72 6C 64 20 49 6E 69 74 00.
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): 0x013B8660 is GEventPackageFileName (CWideString; Ego_r.pdb + FableWin.pdb
//   `dynamic initializer for 'GEventPackageFileName'', initializer 0x01219F80 landed by agentFAM09; Anniv360 ?GEventPackageFileName@@3VCWideString@@A),
//   read through CWideString::operator const wchar_t*() const 0x0099AF00 (fable_string.h; the ??BCWideString@@QBEPBGXZ spelling the landed
//   0x0099CF10 binds) into the protected InitEventPackageLoading / InitEventPackageSaving(const wchar_t*) (Ego_r.pdb
//   ?InitEventPackageLoading@CMainGameComponent@@IAE_NPB_W@Z; retail builds without a native wchar_t). Was g_obj (a GObj with GetPtr).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Naming (NF481 gen): 0x009E9F40 ?DisplayProgress@NProgressDisplay@@YIXABVCCharString@@M_N1@Z (was @DisplayProgress@16, FREE)
//   NF239 (2026-11-22, 0x0122DEE0 census): retail pushes the -1.0f literal at 0x0122DEE0 here (Fable.exe: 00 00 80 BF); the row
//   had 0.5f (__real@3f000000), which graded only because relocation fields are masked.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0041735a (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?InitWorld@CMainGameComponent@@IAEXXZ
// Flags: /O2 /Oy /W3 /Os
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_INIT_PASS30
#define FABLE_RETAIL_CMAINGAMECOMPONENT_CTOR
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CWORLD_CTOR_PASS23
#define FABLE_RETAIL_INIT_WORLD_PASS33
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CWorldInit.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/NProgressDisplay.h"

extern CWideString GEventPackageFileName;
extern unsigned char g_flag1, g_flag2;

inline CWorldInit::CWorldInit()
    : Component(0), ScavengeWorld(0), PlayerManager(0), DefinitionManager(0), DisplayEngine(0)
{
}

void CMainGameComponent::InitWorld()
{
    CWorldInit init;
    init.Component = this;
    init.PlayerManager = PPlayerManager.get();
    init.DefinitionManager = &CGameDefinitionManager::Get();
    PWorld.reset(new CWorld(init));
    if (g_flag1)
        InitEventPackageLoading(GEventPackageFileName);
    if (g_flag2)
        InitEventPackageSaving(GEventPackageFileName);
    NProgressDisplay::DisplayProgress("Init World Init", -1.0f, false, false);
    PWorld->Init();
}
