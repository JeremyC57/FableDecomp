// CLocalDetailCacheMap::OnMapVisibilityChanged(bool)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDE160, oracle length 39 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  mov al,[esp+4] ; test al,al ; push esi ; mov esi,ecx ; jne R ; mov eax,[esi+4] ; push eax ; lea ecx,[esi+0Ch] ; call CQuadTreeElement::UnloadStaticContents ; mov ecx,[esi+4] ; test ecx,ecx ; je R ; call <file block manager flush> ; R: pop esi ; ret 4
// engine/CLocalDetailCacheMap.h (PDB): +0x04 FileBlockManager, +0x0C CQuadTreeElement QuadTree.
// When the map goes invisible the quad tree drops its static contents back to the file-block
// manager (0x00BDE020, argument = manager) and the manager, if present, releases finished blocks
// (0x00BE04F0, __fastcall). Becoming visible needs no work here.
// Leaf: ?OnMapVisibilityChanged@CLocalDetailCacheMap@@QAEX_N@Z
// Header port (HP6, 2026-11-29; RHP5-7 package 9 self_madeup, gen_madeup.py): defined on the real class of
//   engine/CLocalDetailCacheMap.h (declaration line 25, opt-in FABLE_RETAIL_CLOCALDETAILCACHEMAP_ONMAPVISIBILITYCHANGED), the Ego_r.pdb / FableWin.pdb spelling.
//   Was ?OnMapVisibilityChanged@CLocalDetailCacheMap_Methods@@QAEX_N@Z (the local stand-in `struct CLocalDetailCacheMap_Methods : CLocalDetailCacheMap {...`).
//   Body unchanged.
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_ONMAPVISIBILITYCHANGED
#include "engine/CLocalDetailCacheMap.h"

struct CQuadTreeElementCalls {
    void UnloadStaticContents(CEngineStaticMapFileBlockManager* manager);   // 0x00BDE020
};

struct CFileBlockManagerCalls {
};


// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x00BE04F0 ?DeleteUnusedBlocks@CEngineStaticMapFileBlockManager@@QAEXXZ (was ?RemoveFinishedBlocks@CFileBlockManagerCalls@@QAEXXZ)
class CEngineStaticMapFileBlockManager { public: void DeleteUnusedBlocks(); };
void CLocalDetailCacheMap::OnMapVisibilityChanged(bool visible)
{
    if (!visible) {
        reinterpret_cast<CQuadTreeElementCalls*>(&this->QuadTree[0])->UnloadStaticContents(this->FileBlockManager);
        CFileBlockManagerCalls* manager = reinterpret_cast<CFileBlockManagerCalls*>(this->FileBlockManager);
        if (manager)
            reinterpret_cast<CEngineStaticMapFileBlockManager*>(manager)->DeleteUnusedBlocks();
    }
}