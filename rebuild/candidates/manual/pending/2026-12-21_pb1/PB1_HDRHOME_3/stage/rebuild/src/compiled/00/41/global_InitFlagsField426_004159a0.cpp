// Leaf: ??0CGameEvent@@QAE@XZ
// Name fix (PB1, kit PB1_HDRHOME_3): self respelt from ?InitFlags_Field4_26@T@@QAEPAU1@XZ to the Ego_r.pdb + FableWin.pdb spelling
//   ??0CGameEvent@@QAE@XZ that the landed caller(s) already bind (wrong binding: they bound a non-row pick-any copy). The row emits the body
//   from the copy owner 0x00416E78's own declarations as the pick-any COMDAT through the address-of helper (rule-3 inline + address-of
//   home); comdat_cmp IDENTICAL to 0x00416E78's copy, grade MATCH.
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_ADDGAMEEVENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_EVENTISSYSTEMEVENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PROCESSEVENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PPLAYERINTERFACE
#define FABLE_RETAIL_CMAINGAMECOMPONENT_EVENTPACKAGES
#define FABLE_RETAIL_CMAINGAMECOMPONENT_EDITOR
#define FABLE_RETAIL_CNETWORKCLIENT_UPDATE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CSYSTEMMANAGER_APPACTIVE
#define FABLE_RETAIL_CINPUTMANAGER_UPDATECHECKSUM
#define FABLE_RETAIL_CCHECKSUM_CTOR_THREE
#define FABLE_RETAIL_CGAMEEVENT_DEFAULT_CONSTRUCTOR_PASS26
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDISKFILEWIN32
#include "engine/CChecksum.h"
#include "engine/CInputManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CGameEvent.h"
#include "engine/CCamera.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/CWorld.h"
#include "engine/CSystemManager.h"
#include "engine/CGamePlayerInterface.h"
extern CInputManager* GPInputManager;

namespace {
// Construction scaffolding (rule 3 home helper): the out-of-line construction makes VC7.1 emit the inline constructor's COMDAT
//   in this unit (retail 0x004159A0 is that out-of-line copy); file-local, never called.
#pragma inline_depth(0)
CGameEvent* ConstructOne()
{
    return new CGameEvent();
}
#pragma inline_depth()
}