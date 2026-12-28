#ifndef FABLE_ENGINE_CRENDERMANAGER_H
#define FABLE_ENGINE_CRENDERMANAGER_H
// Retail CRenderManager (movie row 0x006286F0): RTTI (vtable 0x0129B400) CRenderManager : CRenderManager2D, offset 0.
// CDisplayManager's creator 0x009C0FD0 allocates 0x3EA4 bytes and the inline constructor is the CRenderManager2D
// constructor 0x009D9A30 plus the vtable store: no own data member. Constructor: Ego_r.pdb
// ??0CRenderManager@@QAE@AAVCDisplayManager@@ABVCWideString@@K@Z (declaration only; not defined by any retail row yet).
#include "engine/CRenderManager2D.h"
class CDisplayManager; class CWideString;
class CRenderManager : public CRenderManager2D {
public:
#ifdef FABLE_RETAIL_CRENDERMANAGER_CTOR_INLINE
    // Opt-in (rows 0x009C0E50, 0x009C1050): the body stands in the header (FableWin.pdb: lib_render_manager.hpp 12) and is expanded in Fable.exe. Needs
    // FABLE_RETAIL_CRENDERMANAGER2D_LIFETIME_PASS23.
    CRenderManager(CDisplayManager& display_manager,const CWideString& shader_resource_path,unsigned long flags):CRenderManager2D(display_manager,shader_resource_path,flags) {}
#else
    CRenderManager(CDisplayManager&,const CWideString&,unsigned long);
#endif
#ifdef FABLE_RETAIL_CRENDERMANAGER_ONVIEWPORTCHANGED
    // Opt-in (asm round 2b, row 0x009BEF80): the empty viewport-change hook 0x00A0AAC0 (landed row, descriptive name; no PDB
    // symbol), called by CDisplayManager::SetViewport through PRenderManager.
    void OnViewportChanged();                                            // 0x00A0AAC0
#endif
};
FABLE_STATIC_ASSERT_AT(18, sizeof(CRenderManager) == 0x3ea4);
#endif // FABLE_ENGINE_CRENDERMANAGER_H
