// Leaf: ?InitWorld@CMainGameComponent@@IAEXXZ
// Literal (NF415, 2026-11-25): retail 0x0122EEA4 is the text "Init World Init".
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): 0x013B8660 is GEventPackageFileName (CWideString; Ego_r.pdb + FableWin.pdb
//   `dynamic initializer for 'GEventPackageFileName'', initializer 0x01219F80 landed by agentFAM09; Anniv360 ?GEventPackageFileName@@3VCWideString@@A),
//   read through CWideString::operator const wchar_t*() const 0x0099AF00 (fable_string.h; the ??BCWideString@@QBEPBGXZ spelling the landed
//   0x0099CF10 binds) into the protected InitEventPackageLoading / InitEventPackageSaving(const wchar_t*) (Ego_r.pdb + FableWin.pdb
//   ?InitEventPackageLoading@CMainGameComponent@@IAE_NPB_W@Z; retail builds without a native wchar_t).
// Header port (F571-4, WH3F, 2026-12-01; NF571's draft): `this` is engine/CMainGameComponent.h (INIT_PASS30 declares InitWorld, CTOR types
//   PPlayerManager +0x1C, EVENTPACKAGES types PWorld boost::scoped_ptr<CWorld> +0x24, the new EVENTPACKAGE_INIT_DECLS declares the two
//   event-package calls). The world is built as `new CWorld(init)` from a CWorldInit local (engine/CWorldInit.h, new INLINE_CTOR opt-in:
//   retail zero-stores the local in place), so the callees bind their PDB spellings: 0x004A67D0 ??0CWorld@@QAE@ABVCWorldInit@@@Z,
//   0x004193E8 ?reset@?$scoped_ptr@VCWorld@@@boost@@QAEXPAVCWorld@@@Z (FableWin.pdb, one PDB set), 0x0099EBF0 / 0x0099EAE0 CCharString.
//   The progress text is a block-scoped local: retail builds it at [ebp-4] before the float argument and destroys it before PWorld->Init()
//   (slot 9, +0x24); an argument temporary is built after the float (one byte short, NF571's probe).
//   g_flag1 / g_flag2 (0x013B85F8 / 0x013B85F7) keep HEAD's stand-in names.
#define FABLE_RETAIL_CMAINGAMECOMPONENT_INIT_PASS30
#define FABLE_RETAIL_CMAINGAMECOMPONENT_CTOR
#define FABLE_RETAIL_CMAINGAMECOMPONENT_EVENTPACKAGES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_CTOR_PASS23
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CWORLDINIT_INLINE_CTOR
#define FABLE_RETAIL_CMAINGAMECOMPONENT_EVENTPACKAGE_INIT_DECLS
#include "fable_string.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorldInit.h"
#include "engine/CWorld.h"
#include "engine/CGameDefinitionManager.h"
// Naming (NF481 gen): 0x009E9F40 ?DisplayProgress@NProgressDisplay@@YIXABVCCharString@@M_N1@Z (PDB declaration, bodiless)
namespace NProgressDisplay { void __fastcall DisplayProgress(CCharString const &, float, bool, bool); }
extern CWideString GEventPackageFileName;   // 0x013B8660
extern unsigned char g_flag1, g_flag2;
void CMainGameComponent::InitWorld()
{
    CWorldInit init;
    init.Component = this;
    init.PlayerManager = PPlayerManager.get();
    init.DefinitionManager = &CGameDefinitionManager::Get();
    PWorld.reset(new CWorld(init));
    if (g_flag1) InitEventPackageLoading(GEventPackageFileName);
    if (g_flag2) InitEventPackageSaving(GEventPackageFileName);
    {
        CCharString text("Init World Init");
        // NF239 (0x0122DEE0 census): retail pushes the -1.0f literal at 0x0122DEE0. NF487 (R485-3): PDB order.
        NProgressDisplay::DisplayProgress(text, -1.0f, false, false);
    }
    PWorld->Init();
}
