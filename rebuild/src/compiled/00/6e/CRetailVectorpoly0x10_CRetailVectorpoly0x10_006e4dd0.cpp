// public: __thiscall std::vector<class CActiveSoundInfo, class std::allocator<class CActiveSoundInfo>>::~vector<class CActiveSoundInfo, class std::allocator<class CActiveSoundInfo>>(void)
// Leaf: ??1?$vector@VCActiveSoundInfo@@V?$allocator@VCActiveSoundInfo@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E4DD0; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_A1; best evidence, one source): the retail caller 0x006E2ED0 (CTCTalk::GetCurrentLipSyncFrameData) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ??1CRetailVector_poly0x10@@QAE@XZ.
// Model: the caller 0x006E2ED0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_PEEKSAMPLEBANK
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTALK
#define FABLE_RETAIL_CTCTALK_LIPSYNC
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CTCSOUNDPLAYER_TALKFRIEND
#define FABLE_RETAIL_CTHINGSOUNDEMITTER_SOUNDEMITTER
#define FABLE_RETAIL_CTHINGSOUNDEMITTER_TALKFRIEND
#define FABLE_RETAIL_CASOUNDEMITTER_ACTIVESAMPLEINFO_ORDER
#define FABLE_RETAIL_CASOUNDMANAGER_BANKLOOKUP
#define FABLE_RETAIL_CLIPSYNCDATABANK_LIPSYNCDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_DTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_GAMESCRIPTINTERFACE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_WASRENDERED
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCTalk.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CThingSoundEmitter.h"
#include "engine/CASoundEmitter.h"
#include "engine/CActiveSoundInfo.h"
#include "engine/CASoundManager.h"
#include "engine/CLipSyncDataBank.h"
#include "engine/CLipSyncSampleData.h"
#include "engine/CCountedPointer.h"
#include "engine/CWorld.h"
#include "engine/CGameScriptInterface.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CMainGameComponent.h"
#include "engine/GFGetTime.h"
template  std::vector<CActiveSoundInfo, std::allocator<CActiveSoundInfo> >::~vector<CActiveSoundInfo, std::allocator<CActiveSoundInfo> >();
