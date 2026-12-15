// CPlayerGui::ForceClearGui() -- tells every GUI illustrator (CDrawBase) to clear its primitives
// Leaf: ?ForceClearGui@CPlayerGui@@QAEXXZ
// Retail: Fable.exe @ 0x004382C0, 30 bytes. Ego_r.pdb ?ForceClearGui@CPlayerGui@@QAEXXZ (release\player_gui.obj proc 71, 0x0044B0F0,
// 35 bytes) / FableWin.pdb 0x01A7CAC0; the landed caller CTCBoastUI::Activate 0x0056AD40 binds this name here (0x0056AEAD, on a
// fresh read of the CPlayerGui singleton word, right after Close 0x00438400). Ego_r orders ClearGui 0x0044B060 / ForceClearGui
// 0x0044B0F0 / PrepareForLoad 0x0044B120 and retail puts this body right after the landed ClearGui 0x00438230; PrepareForLoad is
// the 136-byte 0x00438460 (bound so by CWorld 0x004A0220). Respelt (PLAN3 N1 kit N1_INV1) from ?PrepareForLoad@CPlayerGui@@QAEXXZ,
// the self of 0x00438460 too (engine/CPlayerGui.h FABLE_RETAIL_CPLAYERGUI_CLOSE note; the NAME_FIX it records).
// Body: std::for_each(Illustrators.begin(), Illustrators.end(), std::mem_fun(&NPlayerGui::CDrawBase::ClearPrimitives)) --
// STLport for_each 0x0043F310 is __fastcall (hidden return slot in ecx, first in edx, last and the functor on the stack);
// 0x0043E430 is the compiler's vcall thunk for CDrawBase slot 1 (`mov eax,[ecx] ; jmp [eax+4]`; base body is a bare `ret`).
// CDrawBase has no virtual destructor -- its vtables are two slots long (e.g. CDrawMoney 0x0125A544, CDrawMiniMap 0x0125A634):
//   slot 0 = ClearPrimitivesIfNecessary (PDB ?ClearPrimitivesIfNecessary@CDrawBase@NPlayerGui@@UAEXXZ) and slot 1 =
//   ClearPrimitives (landed CDrawMiniMap override 0x00644660, the empty base 0x00442760; PDB ?ClearPrimitives@CDrawBase@NPlayerGui@@UAEXXZ).
// Layout: Illustrators (STLport vector<NPlayerGui::CDrawBase*>) at retail +0x2c0 (Ego_r.pdb +0x2d0); engine/CPlayerGui.h has
// the PDB offsets, so the class is modelled locally as in ForceOpen 0x004374D0 (in-place respell of that model; T3 header port).
namespace NPlayerGui {
class CDrawBase {
public:
    virtual void ClearPrimitivesIfNecessary();           // slot 0
    virtual void ClearPrimitives();                      // slot 1
};
}
namespace std {
template <class Arg, class Result> struct unary_function { typedef Arg argument_type; typedef Result result_type; };
template <class R, class T> class mem_fun_t : public unary_function<T*, R> {
    typedef R (T::*fun_type)();
    fun_type f;
public:
    explicit mem_fun_t(fun_type pf) : f(pf) {}
    R operator()(T* p) const { return (p->*f)(); }
};
template <class R, class T> inline mem_fun_t<R, T> mem_fun(R (T::*f)()) { return mem_fun_t<R, T>(f); }
template <class InputIter, class Function>
Function __fastcall for_each(InputIter first, InputIter last, Function f);      // 0x0043F310 (out of line)
template <class T> class vector {
public:
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    T* begin() { return _M_start; }
    T* end() { return _M_finish; }
};
}
class CPlayerGui {
public:
    unsigned char                         _pad00[0x2c0];
    std::vector<NPlayerGui::CDrawBase*>   Illustrators;  // +0x2c0
    void ForceClearGui();
};
void CPlayerGui::ForceClearGui()
{
    std::for_each(Illustrators.begin(), Illustrators.end(), std::mem_fun(&NPlayerGui::CDrawBase::ClearPrimitives));
}