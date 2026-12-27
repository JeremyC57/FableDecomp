#ifndef FABLE_ENGINE_CVERTEXSHADERCONSTANTLAYOUTEMPTY_H
#define FABLE_ENGINE_CVERTEXSHADERCONSTANTLAYOUTEMPTY_H
#include "rebuild_abi.h"
#include "engine/CVertexShaderConstantLayout.h"
// New 2026-11-03 (Codex pass 13 row 0x009DA9F0; Ego_r.pdb / FableWin.pdb declarations, Codex evidence/009da9f0_*_types.json).
class CVertexShaderConstantLayoutEmpty : public CVertexShaderConstantLayout {
public: virtual CCharString PeekName() const;
#ifdef FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUTEMPTY_IMPLICIT_DTOR
    // Opt-in (row 0x009E1690): the destructor is the implicit one; retail's deleting destructor 0x009E1850 calls the base's 0x0098D710 directly.
#else
public: virtual ~CVertexShaderConstantLayoutEmpty();
#endif
public:CVertexShaderConstantLayoutEmpty();
};
#endif
