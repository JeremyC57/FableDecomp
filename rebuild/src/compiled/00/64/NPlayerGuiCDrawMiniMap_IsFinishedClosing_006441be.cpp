// Leaf: ?IsFinishedClosing@CDrawMiniMap@NPlayerGui@@QBE_NXZ
// NF552 (2026-11-30; F548-5 / item 2, binder respell, R522-7 rename inside the row-local model): the CDisplayEngine model's IsScreenFullyFadedOut
//   is const, so this row binds 0x004A9210 under its landed PDB self ?IsScreenFullyFadedOut@CDisplayEngine@@QBE_NXZ (Ego_r.pdb / FableWin.pdb; was
//   the non-const stand-in ?IsScreenFullyFadedOut@CDisplayEngine@@QAE_NXZ, in no PDB set). Bytes unchanged.
#pragma optimize("s", on)
// NPlayerGui::CDrawMiniMap::IsFinishedClosing() -- true unless the map is still active with the screen faded out, the world showing the mini map on region load and the fade active
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006441BE, length 56 bytes.
// Callees: CDisplayEngine::IsScreenFullyFadedOut @ 0x004A9210 (on the component's display engine, `[Component+28h]`), CWorld::IsDisplayingMiniMapOnRegionLoad
// @ 0x0049E9F0 (on CDrawBase::World +0xc).
// Layout: as IsFinishedOpening @ 0x00644179 -- the retail offsets are 0x20 below the engine header's PDB layout (Active +0xe9, FadeInOut +0x100), so
// the class is modelled locally with the PDB names. Shape: four tests in source order through `&&`, `xor al,al` / `mov al,1` results.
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
    bool IsFinishedClosing() const;
};

bool CDrawMiniMap::IsFinishedClosing() const
{
    if (Active != 0 && Component->m_pDisplayEngine->IsScreenFullyFadedOut() && World->IsDisplayingMiniMapOnRegionLoad() && FadeInOut.Active != 0)
        return false;
    return true;
}

}