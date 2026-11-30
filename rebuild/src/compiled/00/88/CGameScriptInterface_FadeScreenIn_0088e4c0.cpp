// Leaf: ?FadeScreenIn@CGameScriptInterface@@UAEXXZ
// NF558 (2026-11-30, callee NAME_FIX R499-2): retail `mov eax,[ecx+0Ch] ; mov byte [eax+0D8h],0 ; jmp 0x006E7270`: the tail jump is the
//   protected CGameScriptInterface::EndFadeScreen (Ego_r 0x008CAE10 jmp ?EndFadeScreen@CGameScriptInterface@@IAEXXZ; FableWin 0x02A8A5A0
//   calls SetScreenFadeOutLockFlag then EndFadeScreen; the spelling the landed 0x0088E520 EndCutFade binds to 0x006E7270), declared by
//   engine/CGameScriptInterface.h under FABLE_RETAIL_CGAMESCRIPTINTERFACE_ENDCUTFADE_CALLEES; was the free stand-in
//   ?CGameScriptInterface_DoFade@@YIXPAVCGameScriptInterface@@@Z.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CGAMESCRIPTINTERFACE_ENDCUTFADE_CALLEES
#include "engine/CGameScriptInterface.h"  // retyped onto the PDB layout; byte parity re-verified
class CDisplayEngine { public: char pad[0xd8]; unsigned char flag; };
void CGameScriptInterface::FadeScreenIn()
{
    CGameScriptInterface* self = this;
    self->DisplayEngine->flag = 0;
    self->EndFadeScreen();
}
// Flatten route (flatten_pilot v4, NF324): CGameScriptInterface_FadeScreenIn -> CGameScriptInterface::FadeScreenIn, the RTTI-placed PDB member; class model: engine/CGameScriptInterface.h under FABLE_RETAIL_NSCRIPT.
