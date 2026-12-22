// std::vector<CAbilityButtonGuiDef>::operator=(const std::vector<CAbilityButtonGuiDef>&) -- STLport 4.6 _vector.c vector assignment
// Leaf: ??4?$vector@VCAbilityButtonGuiDef@@V?$allocator@VCAbilityButtonGuiDef@@@std@@@std@@QAEAAV01@ABV01@@Z
// Flags: /O2 /Oy /W3 /O1 /Oy-
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046F06A; element size 0x5c bytes.
// Identity: CPlayerGuiDef::operator= 0x0046CE2D calls it for its members of this type; _M_clear is 0x0046F191, the element copy constructor 0x0046F1B4.
// Form of the landed 0x0046F565 (vector<CLensFlareElementDef>).
#include "rebuild_abi.h"
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_COPY_SIZE_FORCEINLINE
#include "stlport/fable_containers.h"

class CAbilityButtonGuiDef {
public:
    CAbilityButtonGuiDef(const CAbilityButtonGuiDef& other);                 // 0x0046F1B4
    CAbilityButtonGuiDef& operator=(const CAbilityButtonGuiDef& other);
    virtual ~CAbilityButtonGuiDef();
    unsigned char _body[0x5c - 4];
};
// Fidelity: scaffolding, not retail. size() is expanded in the operator; the unreferenced copy this file emits is the speed-optimised one of its home 0x0043CAC0
#pragma optimize("s", off)
#pragma optimize("t", on)
template<> FABLE_FORCEINLINE std::vector<CAbilityButtonGuiDef>::size_type std::vector<CAbilityButtonGuiDef>::size() const
{
    return size_type(this->_M_finish - this->_M_start);
}
#pragma optimize("s", on)
template std::vector<CAbilityButtonGuiDef>& std::vector<CAbilityButtonGuiDef>::operator=(const std::vector<CAbilityButtonGuiDef>&);
