#ifndef FABLE_ENGINE_NPLAYERGUI_CDRAWBASE_H
#define FABLE_ENGINE_NPLAYERGUI_CDRAWBASE_H
// NPlayerGui::CDrawBase (new, chunk 765): RTTI .?AVCDrawBase@NPlayerGui@@ (no bases, polymorphic). Ego_r.pdb members (struct_layouts_egor.tsv,
// 44 bytes): vptr +0, PlayerGui +0x04, PlayerManager +0x08, World +0x0C, Component +0x10, Bank +0x14, Drawing +0x18, PrimitiveHandles
// (vector<CEnginePrimitiveHandle>, PDB 16 bytes, retail STLport 12) +0x1C: retail sizeof 0x28 (CDrawNPCName's Name sits at +0x28).
// Name set: ??1CDrawBase@NPlayerGui@@QAE@XZ (non-virtual), the virtuals ?ClearPrimitives@..UAEXXZ / ?ClearPrimitivesIfNecessary@..UAEXXZ
// (slot order unproven, so they are declared for the vptr only), ?IsDrawing@..QBE_NXZ, ?SetAsDrawing@..QAEX_N@Z.
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#include "engine/CEnginePrimitiveHandle.h"
#endif
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_GETPLAYER_CALLED
class CPlayer;
#endif
class CPlayerGui; class CPlayerManager; class CWorld; class CMainGameComponent; class CGraphicDataBank; class CEnginePrimitiveHandle;
#if defined(FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CLEAREFFECTS) || defined(FABLE_RETAIL_NPLAYERGUI_CURSOR_ORIGINAL_DECLARATIONS_PASS22)
template<class T> class CIntelligentPointer;
namespace NParticleEngine { class CParticleEmitter; }
#endif
#if defined(FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_ORIGINAL_GETPLAYER) || defined(FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_ORIGINAL_REFERENCES)
#include "engine/CPlayerManager.h"
#endif
namespace NPlayerGui {
#ifdef FABLE_RETAIL_NPLAYERGUI_CURSOR_ORIGINAL_DECLARATIONS_PASS22
// Both original PDB field lists agree on user methods, generated specials, and virtual slots.
class CDrawBase {
public:
    CDrawBase(CPlayerGui&,std::vector<CDrawBase*>&);
    bool IsDrawing() const { return Drawing; }
    void SetAsDrawing(bool drawing) { Drawing=drawing; }
    static void FABLE_FASTCALL ClearEffects(std::vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> >&);
    virtual void ClearPrimitivesIfNecessary();
    virtual void ClearPrimitives();
    unsigned char ScaleAlpha(unsigned char) const;
    const CPlayer& GetPlayer() const;
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_GETPLAYER_DECL
    // Opt-in (row 0x00657D90): called out of line. Declaration only.
    CPlayer& GetPlayer();                                                // 0x00643D7C
#else
    CPlayer& GetPlayer() { return PlayerManager.GetMainPlayer(); }
#endif
protected:
    CPlayerGui& PlayerGui;
    CPlayerManager& PlayerManager;
    CWorld& World;
    const CMainGameComponent& Component;
    const CGraphicDataBank& Bank;
    bool Drawing;
    std::vector<CEnginePrimitiveHandle> PrimitiveHandles;
};
#ifdef FABLE_RETAIL_DRAW_MONEY_CTOR_PASS33
// The global GUI registers a CDrawMoney at 0064d2c5. Its first virtual overrides the base at 0125a544.
class CDrawMoney : public CDrawBase {
public:
    CDrawMoney(CPlayerGui&, std::vector<CDrawBase*>&);
    virtual void ClearPrimitivesIfNecessary();
};
#endif
#else
class CDrawBase {
public:
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_ORIGINAL_REFERENCES
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_GETPLAYER_CALLED
    CPlayer& GetPlayer();
#else
    // Both original PDBs: PlayerManager is a reference, and GetPlayer calls its non-const overload.
    CPlayer& GetPlayer() { return PlayerManager.GetMainPlayer(); }
#endif
#elif defined(FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_ORIGINAL_GETPLAYER)
    // Retail opt-in (Codex pass22): both PDB overloads and native00643D7C tail-call00449970.
    CPlayer& GetPlayer() { return PlayerManager->GetMainPlayer(); }
#elif defined(FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_GETPLAYER_CALLED)
    // Retail opt-in (Codex pass 24): both PDBs and the call to 0x00643D7C.
    CPlayer& GetPlayer();
#endif
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
    // Retail opt-in (chunk 863, row 0x0043B570 CPlayerGui::CPlayerGui): Ego_r.pdb / FableWin.pdb
    // ??0CDrawBase@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z,
    // out of line at 0x0064CC65 (the inline CDrawNPCName ctor calls it: `push illustrators ; push gui ; call`). Declaration only.
    CDrawBase(CPlayerGui& playerGui, std::vector<CDrawBase*>& illustrators);   // 0x0064CC65
#endif
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
    // Retail opt-in (agentFAM10, 2026-11-12, the CCountedPointer<NPlayerGui::CDraw*>::DeleteData rows 0x00443580..0x00443A60): retail
    // expands the destruction inside each deleter with no vptr store -- only the PrimitiveHandles vector's teardown is left (every
    // handle's virtual destructor, slot 0 flag 0, then free of the block) before operator delete: the implicit destructor, so none is
    // declared here. Default unchanged.
#else
    ~CDrawBase();
#endif
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
    // Retail opt-in (wfA2, row 0x00439070 CPlayerGui::DrawPreparePrimitivesForEngine): the two virtuals in retail slot order.
    // rebuild/manifest/rtti-vtables.tsv: CDrawNPCName (no override) slot 0 = 0x00644627, the base ClearPrimitivesIfNecessary
    // (`cmp byte ptr [ecx+18h],0 ; jne` = Drawing, then the handles cleared); CDrawMiniMap slot 1 = 0x00644660, its landed
    // ClearPrimitives. The row's for_each(..., mem_fun(&CDrawBase::ClearPrimitivesIfNecessary)) pushes the slot-0 vcall thunk
    // 0x0043E420 (`jmp [eax]`), ForceClearGui 0x004382C0 (ClearPrimitives) the slot-1 thunk 0x0043E430. Same vptr, no layout change.
    virtual void ClearPrimitivesIfNecessary();
    virtual void ClearPrimitives();
#else
    virtual void ClearPrimitives();
    virtual void ClearPrimitivesIfNecessary();
#endif
    bool IsDrawing() const { return Drawing; }
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_SETASDRAWING
    // Retail opt-in (chunk Q22, row 0x00649E8B CDrawFishingGame::Draw): FableWin.pdb ?SetAsDrawing@CDrawBase@NPlayerGui@@QAEX_N@Z
    // (named in this header's comment above; no out-of-line copy in Ego_r.pdb or Fable.exe: the row stores Drawing +0x18 in place,
    // `mov byte ptr [edi+18h],1` at 0x00649EFB). No layout change.
    void SetAsDrawing(bool drawing) { Drawing = drawing; }
#endif
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
    // Retail opt-in (chunk 867, row 0x0064BFBA CDrawHighlightingTargetingCursor::Draw): Ego_r.pdb ?ScaleAlpha@CDrawBase@NPlayerGui@@QBEEE@Z
    // (out of line at 0x00643D5D; the landed DrawIcon 0x00645292 calls it as the sprite alpha), declaration only; and PrimitiveHandles as
    // the vector of CEnginePrimitiveHandle objects it is (8-byte elements: the row passes `&PrimitiveHandles[1]` as `[this+1Ch]+8` to
    // CIEngine::SetPersistentPrimitive and for_each's Clear over begin()..end()).
    unsigned char ScaleAlpha(unsigned char alpha) const;                 // 0x00643D5D
#endif
#if defined(FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_SCALEALPHA) && !defined(FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES)
    // Retail opt-in (agentNF29 name-fix, row 0x00643D5D itself): the same ScaleAlpha declaration as the HANDLES opt-in, without the
    // CEnginePrimitiveHandle element type (the row's own TU needs only PlayerGui). No layout change.
    unsigned char ScaleAlpha(unsigned char alpha) const;                 // 0x00643D5D
#endif
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CLEAREFFECTS
    // Retail opt-in (wf3, row 0x00646580 CDrawMeleeActionButtonEffects::Draw): Ego_r.pdb / FableWin.pdb
    // ?ClearEffects@CDrawBase@NPlayerGui@@SIXAAV?$vector@V?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@...@Z, static
    // __fastcall, out of line at 0x006445BA (landed; the row calls it as `lea ecx,[esi+28h] ; call`). Declaration only.
    static void FABLE_FASTCALL ClearEffects(std::vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> >& effects);   // 0x006445BA
#endif
protected:
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_ORIGINAL_REFERENCES
    // Both original TPI field lists: references at04/08/0c/10/14, last two reference const objects.
    CPlayerGui& PlayerGui;
    CPlayerManager& PlayerManager;
    CWorld& World;
    const CMainGameComponent& Component;
    const CGraphicDataBank& Bank;
#else
    CPlayerGui* PlayerGui;                                               // +0x04
    CPlayerManager* PlayerManager;                                       // +0x08
    CWorld* World;                                                       // +0x0c
    CMainGameComponent* Component;                                       // +0x10
    CGraphicDataBank* Bank;                                              // +0x14
#endif
    bool Drawing;                                                        // +0x18
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
    std::vector<CEnginePrimitiveHandle> PrimitiveHandles;                // +0x1c vector<CEnginePrimitiveHandle> (12 bytes, 8-byte elements)
#else
    std::vector<CEnginePrimitiveHandle*> PrimitiveHandles;               // +0x1c vector<CEnginePrimitiveHandle> (12 bytes; element type opaque here)
#endif
};
#endif

}
FABLE_STATIC_ASSERT_AT(76, sizeof(NPlayerGui::CDrawBase) == 0x28);
#endif
