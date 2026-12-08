#ifndef FABLE_ENGINE_NUISYSTEM_CACTIONPARAMSTRING_H
#define FABLE_ENGINE_NUISYSTEM_CACTIONPARAMSTRING_H
// NUISystem::CActionParamString (new shared header, chunk 886, row 0x0041E6D3 NUISystem::CManager::Action): the wide-string action
// parameter. FableWin.pdb ??0CActionParamString@NUISystem@@QAE@AAVCWideString@@@Z; Ego_r.pdb layout (struct_layouts_egor.tsv,
// 12 bytes): the CActionParam base (vptr +0, ActionParamType +4) and CWideString Value +8. Action reads Value in place
// (`add ecx,8 ; call ?ToCharString@CWideString@@QBE?AVCCharString@@XZ`, 0x0041F926 PLAY_MOVIE, 0x0041EEFF TAKE_BOAST).
#include "engine/NUISystem_CComponent.h"
namespace NUISystem {
class CActionParamString : public CActionParam {
public:
#ifdef FABLE_RETAIL_CACTIONPARAMSTRING_INLINE_CTOR
    // DEF53 opt-in (rows 0x0055FEC0 / 0x0055B040, which construct it inline, and 0x0054DB10): the in-class body (type 4 at +4, the value
    // copied into Value +8), as engine/NUISystem_CClickable.h's own copy; retail's out-of-line instance is 0x0054DAE0.
    CActionParamString(CWideString& value) : CActionParam(UI_ACTION_PARAM_TYPE_STRING), Value(value) { }
#else
    CActionParamString(CWideString& value);
#endif
#ifdef FABLE_RETAIL_CACTIONPARAMSTRING_INLINE_DTOR
    // DEF53 opt-in (0x0054DB10 ??_GCActionParamString@NUISystem@@UAEPAXI@Z): user-declared per both PDBs (Ego_r / FableWin LF_ONEMETHOD
    // ~CActionParamString: `public virtual`, not compiler-generated), defined inline so a TU emits retail's inline ??_G body (/O2 at
    // 0x0054DB10: own vftable 0x01249520, ~CWideString on Value, then CActionParam's vftable 0x0122F83C).
    virtual ~CActionParamString() { }
#else
    virtual ~CActionParamString();
#endif
    CWideString Value;                                                // +0x08
};
}
FABLE_STATIC_ASSERT_AT(16, sizeof(NUISystem::CActionParamString) == 0xc);
#endif
