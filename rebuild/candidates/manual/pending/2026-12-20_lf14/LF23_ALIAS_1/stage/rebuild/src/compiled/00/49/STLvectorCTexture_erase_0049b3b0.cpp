// public: class CTexture * __thiscall std::vector<class CTexture, class std::allocator<class CTexture>>::erase(class CTexture *, class CTexture *)
// Leaf: ?erase@?$vector@VCTexture@@V?$allocator@VCTexture@@@std@@@std@@QAEPAVCTexture@@PAV3@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0049B3B0; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_1; best evidence, one source): the retail caller 0x00499D90 (CProgressDisplay::StopProgress) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?erase@CTextureVector@@QAEPAVCTexture@@PAV2@0@Z.
// Model: the caller 0x00499D90's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 1f209eb7c7).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x0049B7F0 binds this address as ?erase@?$vector@VCTexture@@@std@@QAEPAVCTexture@@PAV3@0@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_RENDERTARGET
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERMANAGER2D_LOADINGSCREEN
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GRAPHICBANK
#define FABLE_RETAIL_SINGLETON_ISSETUP
#include "fable_string.h"
#include "engine/C2DBoxF.h"
#include "engine/CRGBColour.h"
#include "engine/CTexture.h"
#include "engine/CSystemManager.h"
#include "engine/CRenderManager.h"
#include "engine/CDisplayManager.h"
#include "engine/CPlayerGui.h"
#include "engine/CProgressDisplay.h"
CSystemManager* __fastcall GFGetSystemManager();
extern double VIRTUAL_SCREEN_WIDTH;
extern double VIRTUAL_SCREEN_HEIGHT;
extern bool   g_bProgressDisplayEnabled;
extern bool   g_bProgressDisplaySuppressed;
extern bool   g_ProgressBlackScreenA;
extern bool   g_bSaveLoadFailed;

template CTexture * std::vector<CTexture, std::allocator<CTexture> >::erase(CTexture *, CTexture *);
