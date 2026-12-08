// CTCTavernGame::DrawBox(const CEnginePrimitivePrepareInfo&) -- draws the main-game score box: nine box handles, the box placed and sized from the tavern-game def in render-target units, on layer 0x47
// Leaf: ?DrawBox@CTCTavernGame@@IAEXABVCEnginePrimitivePrepareInfo@@@Z
// Naming wave 18: PDisplayManager is GPDisplayManager (?GPDisplayManager@@3PAVCDisplayManager@@A); ChatGPT pass 10 audit, raw Ego_r public.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005EC990, 177 bytes (`ret 4`). Ego_r.pdb
// `?DrawBox@CTCTavernGame@@IAEXABVCEnginePrimitivePrepareInfo@@@Z`.
// Callees: CDefClassBase::GetSubDef<CTavernGameDef> 0x005ED4A0 (landed as GetSubDef_005ed4a0) through the inline
//          CTCTavernGame::GetDef (out-of-line copy 0x005EA000); vector<CEnginePrimitiveHandle>::resize(size_type) 0x00443F90;
//          CDisplayManager::GetRenderTargetDimensions() 0x009BEDC0 on g_pDisplayDevice 0x013B8390; the nine-patch box
//          drawer 0x0048E0A2 CSubtitleRenderer::DrawBox (public static `__fastcall`: info in ecx, handles in edx, box and layer
//          on the stack; engine/CSubtitleRenderer.h SUBTITLE_DRAW_TEXT_BOX_PASS30); the def's slot 1 on release.
// Callee name (NFB8, 2026-12-08, acctB_b12b8): FableWin.pdb 0x01A652F6 + Ego_r.pdb name set 0x0049713F
//          ?DrawBox@CSubtitleRenderer@@SIXABVCEnginePrimitivePrepareInfo@@AAV?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@ABVC2DBoxF@@W4EEngine2DLayer@@@Z
//          (bound from B's landed 0x0048FAA0). Was declared as the made-up free ?DrawBox@@YIX...PAUCRetailHandleVector@@... over a
//          local handle-vector stand-in; C2DVector / C2DBoxF are now the shared headers (TLX/TLY/BRX/BRY; the 4-float ctor
//          FABLE_RETAIL_C2DBOXF) and the layer 0x47 is ENGINE_2D_LAYER_4 (EEngine2DLayer, both PDB enumerator sets).
// Layout: retail CTCTavernGame::BoxHandles +0x50 (local model; engine/CTCTavernGame.h carries PDB offsets); retail
//         CTavernGameDef sits 4 below the PDB after its PrizeScores vector: MainGameScoreBoxX +0x188, MainGameScoreBoxY
//         +0x18c, MainGameScoreBoxWidthPC +0x194, MainGameScoreBoxHeight +0x198.
// Shape: `(float)size.Y` is written at each use: VC7.1 converts it once into a compiler temporary that it homes in the
//        def pointer's dead frame word (a named float local takes a frame word of its own), while the width is used
//        through `fimul`; the 4-float C2DBoxF constructor's arguments evaluate right to left
//        onto the x87 stack and are stored into the box temporary in one run. As in GetTotalWinnings (0x005EA310) the
//        def is kept in esi to the short `dec [esi+4] ; jne` release only when VC7.1 sees the GetSubDef body (a
//        stand-in compiled above under `#pragma auto_inline(off)`); only DrawBox is graded.
class CEnginePrimitiveHandle;
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"

#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CSUBTITLERENDERER_DRAWPREPAREPRIMITIVES
#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDED
#define FABLE_RETAIL_SUBTITLE_TEXT_DRAW_PASS29
#define FABLE_RETAIL_SUBTITLE_DRAW_PREPARE_PASS30
#define FABLE_RETAIL_SUBTITLE_DRAW_TEXT_BOX_PASS30
#include "engine/C2DVector.h"
#include "engine/C2DBoxF.h"
class C2DExtentsI { public:
    long X, Y;
    C2DExtentsI() {}
};
class CDisplayManager { public:
    const C2DExtentsI GetRenderTargetDimensions();   // 0x009BEDC0
};
extern CDisplayManager* GPDisplayManager;      // 0x013B8390

// Name fix (NF189, 2026-11-20, q4755): the handle vector's resize 0x00443F90 is the shared STLport
//   vector<CEnginePrimitiveHandle>::resize(size_type) (stlport/fable_containers.h, declared only by
//   FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL). NFB8: the local CRetailHandleVector token is gone; BoxHandles is that vector.

// NF170 (q4278, 2026-11-20): the sub-def call 0x005ED4A0 is the shared CDefClassBase::GetSubDef<CTavernGameDef> template (Ego_r.pdb +
//   FableWin.pdb ??$GetSubDef@VCTavernGameDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCTavernGameDef@@@@@Z; the callee pushes the literal
//   'CTavernGameDef'), its noinline body visible (engine/CDefClassBase_GetSubDef.h FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE), on the
//   shared CDefPointer / CTavernGameDef (Ego_r member names) and fable_string.h. Was a local def / CDefPointer / CDefClassBase model (and
//   local string classes) with a stand-in GetSubDef body.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#include "fable_string.h"
#include "engine/CTavernGameDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/NUISystem_CManager.h"
#include "engine/CSubtitleRenderer.h"

class CThing { public:
    unsigned char  _pad_0x00[0x70];
    CDefClassBase* PDef;                        // +0x70
};

class CTCTavernGame { public:
    virtual void v00();
    CThing*       ParentThing;                  // +0x04 (CTCBase)
    unsigned char _pad_0x08[0x48];
    std::vector<CEnginePrimitiveHandle> BoxHandles;   // +0x50
    void GetDef(CDefPointer<const CTavernGameDef>* out) { ParentThing->PDef->GetSubDef(out); }   // out of line 0x005EA000
    protected:
    void DrawBox(const CEnginePrimitivePrepareInfo& info);
    public:
};

void CTCTavernGame::DrawBox(const CEnginePrimitivePrepareInfo& info)
{
    CDefPointer<const CTavernGameDef> def;
    GetDef(&def);
    BoxHandles.resize(9);
    C2DExtentsI size = GPDisplayManager->GetRenderTargetDimensions();
    CSubtitleRenderer::DrawBox(info, BoxHandles,
              C2DBoxF(def->MainGameScoreBoxX * (float)size.Y, def->MainGameScoreBoxY * (float)size.Y,
                      (def->MainGameScoreBoxX + def->MainGameScoreBoxWidthPC) * size.X,
                      (def->MainGameScoreBoxY + def->MainGameScoreBoxHeight) * (float)size.Y),
              ENGINE_2D_LAYER_4);
}