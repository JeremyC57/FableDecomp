// Leaf: ?clear@?$vector@W4ETutorialCategory@@V?$allocator@W4ETutorialCategory@@@std@@@std@@QAEXXZ
// Name fix (PB1, kit PB1_HDRHOME_2): self respelt from ?CComponent_SetParentColour@@YIXPAUCComponent@@@Z to the FableWin.pdb spelling
//   ?clear@?$vector@W4ETutorialCategory@@V?$allocator@W4ETutorialCategory@@@std@@@std@@QAEXXZ that the landed caller(s) already bind (wrong
//   binding: they bound a non-row pick-any copy). The row emits the body from the copy owner 0x0040C790's own declarations as the explicit
//   instantiation of the member template; comdat_cmp IDENTICAL to 0x0040C790's copy, grade MATCH.
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PASS22_DEFAULTS
#define FABLE_RETAIL_CCONFIGOPTIONSDEFAULTSDEF_PASS22
#define FABLE_RETAIL_STLP_QUEUE
#define FABLE_RETAIL_STLP_DEQUE_PASS22_POP
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CUSERPROFILEMANAGER
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SAVE_PUBLIC    
#define FABLE_RETAIL_CUSERPROFILEMANAGER_VIDEODEFAULTS
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_VIDEODEFAULTS
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_COLOURDEPTH
#define FABLE_RETAIL_CSTARTUPDEFINITIONMANAGER
#include "fable_string.h"
#include "engine/CMainGameComponent.h"
#include "fable_user_profile.h"
#include "engine/CParentDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CStartupDefinitionManager.h"
#include "engine/CSystemManager.h"
#include "engine/Direct3D9Types.h"
#include "engine/CDisplayManager.h"
#include "engine/CNewFrontendGameComponent.h"
#include <stdlib.h>
#ifdef _MSC_VER
#endif
#include "engine/CConfigOptionsDefaultsDef.h"
extern long g_MaxDetailA;
extern long g_MaxDetailB;
extern long g_MaxDetailC;
extern long g_MaxDetailD;
extern long g_DetailA;
extern long g_DetailB;
extern long g_DetailC;
extern long g_DetailD;
extern long g_MaxAntialiasing;
extern long g_MaxResolutionWidth;
extern long g_MaxRefreshRate;
extern long g_MemoryA;
extern long g_MemoryB;
extern const long g_refreshRateOptions[4];

// Explicit instantiation of the shared-header template body: emits the pick-any COMDAT retail 0x00411980 is.
template void std::vector<ETutorialCategory, std::allocator<ETutorialCategory> >::clear();