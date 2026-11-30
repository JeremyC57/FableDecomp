// Leaf: ?Unlock@CTexture@@QAEXK@Z
// Name (NF531, 2026-11-30, PLAN2 P4 E2): the self moves from the row-local scope CTexture_Methods (a derived view of the header class) to
//   the header class CTexture itself, whose declaration gives the PDB spelling ?Unlock@CTexture@@QAEXK@Z; body unchanged.
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE_LOCK
#include "engine/CTexture.h"  // retyped onto the PDB layout; byte parity re-verified
struct IDirect3DTexture9 { void (__stdcall **vtbl)(IDirect3DTexture9*, unsigned long); };
void CTexture::Unlock(unsigned long v){ IDirect3DTexture9* p=this->PD3DTexture; p->vtbl[0x50/4](p, v); }