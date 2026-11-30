#pragma optimize("s", on)
// NPlayerGui::CDrawMiniMap::IsFinishedOpening() -- true unless the map is opening during a region change: then the fade must report open (the screen must be faded out, the world must be showing the mini map on region load and the fade must be active)
// Leaf: ?IsFinishedOpening@CDrawMiniMap@NPlayerGui@@QBE_NXZ
// NF552 (2026-11-30; F548-5 / item 2, binder respell, R522-7 rename inside the row-local model): the CDisplayEngine model's IsScreenFullyFadedOut
//   is const, so this row binds 0x004A9210 under its landed PDB self ?IsScreenFullyFadedOut@CDisplayEngine@@QBE_NXZ (Ego_r.pdb / FableWin.pdb; was
//   the non-const stand-in ?IsScreenFullyFadedOut@CDisplayEngine@@QAE_NXZ, in no PDB set). Bytes unchanged.
// HP13 (2026-11-29, RHP12-3 / HP12 NAME_FIXES): const per Ego_r.pdb 0x006870C4 + FableWin.pdb 0x020E07D6 (QBE; was QAE); the row-local models stay (debt).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00644179, length 69 bytes.
// Callees: CDisplayEngine::IsScreenFullyFadedOut @ 0x004A9210 (on the component's display engine, `[Component+28h]`), CWorld::IsDisplayingMiniMapOnRegionLoad
// @ 0x0049E9F0 (on CDrawBase::World +0xc), CFadeInFadeOutBase::IsOpen @ 0x0048DA30 (sibling call on FadeInOut +0x100).
// Layout: the engine header CDrawMiniMap.h (PDB) places Enabled/Active/OldActive/RegionChange at +0x108..+0x10b and FadeInOut at +0x120, but the
// retail bytes are 0x20 lower (Active +0xe9, RegionChange +0xeb, FadeInOut +0x100 -- the landed SetAsActive @ 0x00643E2E and ClearPrimitivesIfNecessary
// use the same offsets: the CMiniMapDisplay member is smaller in the shipped build), so the class is modelled locally with the PDB names.
// Shape: five tests in source order through `&&`, the fade addressed once (`lea ecx,[esi+100h]`) for its Active byte and the tail call; the
// early-out result is `mov al,1`.
class CDisplayEngine { public:
    bool IsScreenFullyFadedOut() const;            // 0x004A9210 (NF552: const, the Ego_r.pdb / FableWin.pdb ?IsScreenFullyFadedOut@CDisplayEngine@@QBE_NXZ the landed self 0x004A9210 defines; was QAE)
};
class CMainGameComponent { public:
    unsigned char   _pad[0x28];
    CDisplayEngine* m_pDisplayEngine;              // +0x28
};
class CWorld { public:
    bool IsDisplayingMiniMapOnRegionLoad() const;        // 0x0049E9F0
};
class CFadeInFadeOutBase { public:
    unsigned char Active;                          // +0x00
    unsigned char _rest[0x1b];
    bool IsOpen() const;                                 // 0x0048DA30
};

namespace NPlayerGui {

class CDrawMiniMap { public:
    unsigned char       _pad00[0x0c];              // vptr, PlayerGui, PlayerManager
    CWorld*             World;                     // +0x0c (CDrawBase)
    CMainGameComponent* Component;                 // +0x10 (CDrawBase)
    unsigned char       _pad14[0xe8 - 0x14];       // Bank, Drawing, PrimitiveHandles, MiniMap
    unsigned char       Enabled;                   // +0xe8
    unsigned char       Active;                    // +0xe9
    unsigned char       OldActive;                 // +0xea
    unsigned char       RegionChange;              // +0xeb
    unsigned char       Alpha;                     // +0xec
    unsigned char       _padED[0x100 - 0xed];      // ScreenBox
    CFadeInFadeOutBase  FadeInOut;                 // +0x100
    bool IsFinishedOpening() const;
};

bool CDrawMiniMap::IsFinishedOpening() const
{
    if (RegionChange != 0 && Active != 0 && Component->m_pDisplayEngine->IsScreenFullyFadedOut() && World->IsDisplayingMiniMapOnRegionLoad()) {
        const CFadeInFadeOutBase* fade = &FadeInOut;
        if (fade->Active != 0)
            return fade->IsOpen();
    }
    return true;
}

}