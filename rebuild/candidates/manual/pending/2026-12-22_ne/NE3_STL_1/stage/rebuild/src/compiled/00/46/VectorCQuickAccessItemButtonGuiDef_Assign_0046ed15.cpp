// std::vector<CQuickAccessItemButtonGuiDef>::operator=(const std::vector<CQuickAccessItemButtonGuiDef>&) -- STLport 4.6 _vector.c vector assignment
// Leaf: ??4?$vector@VCQuickAccessItemButtonGuiDef@@V?$allocator@VCQuickAccessItemButtonGuiDef@@@std@@@std@@QAEAAV01@ABV01@@Z
// Flags: /O2 /Oy /W3 /O1 /Oy-
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046ED15; element size 0x50 bytes.
// Identity: CPlayerGuiDef::operator= 0x0046CE2D calls it for its members of this type; _M_clear is 0x0046EE0A, the element copy constructor 0x0046EE2D.
// Form of the landed 0x0046F565 (vector<CLensFlareElementDef>).
#include "rebuild_abi.h"
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_FASTCALL_DECL
#include "stlport/fable_containers.h"

class CQuickAccessItemButtonGuiDef {
public:
    CQuickAccessItemButtonGuiDef(const CQuickAccessItemButtonGuiDef& other);                 // 0x0046EE2D
    CQuickAccessItemButtonGuiDef& operator=(const CQuickAccessItemButtonGuiDef& other);
    virtual ~CQuickAccessItemButtonGuiDef();
    unsigned char _body[0x50 - 4];
};
template std::vector<CQuickAccessItemButtonGuiDef>& std::vector<CQuickAccessItemButtonGuiDef>::operator=(const std::vector<CQuickAccessItemButtonGuiDef>&);
