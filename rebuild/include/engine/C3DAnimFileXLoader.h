#ifndef FABLE_ENGINE_C3DANIMFILEXLOADER_H
#define FABLE_ENGINE_C3DANIMFILEXLOADER_H
// Retail opt-in (Codex pass19): original Ego_r/FableWin types and donor calls; native animation rows 00a24d70/00a26ad0. See NAMING_EVIDENCE.md.
#include "engine/C3DAnimFileLoader.h"
class C3DAnimFileXLoader:public C3DAnimFileLoader {
#ifdef FABLE_RETAIL_C3DANIMFILEXLOADER_COMPGEN_DTOR
// Opt-in (kit C_ANIMPHYS_1, row 0x00AA4710): Ego_r.pdb and FableWin.pdb mark the destructor as the compiler's, so the class declares none; its deleting destructor
// calls ~C3DAnimFileLoader 0x00A996D0 itself, as in Fable.exe.
public:C3DAnimFileXLoader(const C3DAnimFileXLoader&);C3DAnimFileXLoader();C3DAnimFileXLoader& operator=(const C3DAnimFileXLoader&);
#else
public:C3DAnimFileXLoader(const C3DAnimFileXLoader&);C3DAnimFileXLoader();virtual ~C3DAnimFileXLoader();C3DAnimFileXLoader& operator=(const C3DAnimFileXLoader&);
#endif
};
FABLE_STATIC_ASSERT_AT(8, sizeof(C3DAnimFileXLoader)==0x5c);
#endif
