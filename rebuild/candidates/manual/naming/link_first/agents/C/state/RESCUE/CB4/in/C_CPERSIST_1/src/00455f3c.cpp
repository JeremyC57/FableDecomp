// CPersistContext::TransferSubComponent(const char* name, CTCNoiseDef& value) -- CRC-check the key, then text-load (mode 0) or text-save (mode 1) the sub-component through a TransferableSubComponent wrapper, otherwise let the component transfer itself in binary
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00455F3C, length 100 bytes.
// Leaf: ??$TransferSubComponent@VCTCNoiseDef@@@CPersistContext@@QAEXPBDAAVCTCNoiseDef@@@Z
// Callees: CPersistContext::CheckCRC @ 0x00404500, TransferSubComponentLoadText @ 0x009BBCC0, TransferSubComponentSaveText
// @ 0x009BADA0, the component's virtual binary transfer (slot 18, `call [eax+48h]`, the context pushed).
// Layout: engine/CPersistContext.h (0x2c bytes): mode +0x18 (0 text load, 1 text save, 2/3 binary).
// The 8-byte frame is the wrapper of engine/CPersistContext_TransferableSubComponent.h (table 0x012338FC, value*).
// Shape: frame-pointer size TU (`push ebp ; mov ebp,esp`, `push dword ptr [ebp+8]`, `leave`):
// `#pragma optimize("y", off)` + `("s", on)`; the binary arm is laid out first (`test ; je` text-load, `cmp 1 ; je` text-save):
// written as `if (mode != 0 && mode != 1) binary; else if (mode == 1) save; else load;` (a switch gives `sub ; dec`, the
// mode == 0 ladder lays the load arm first); the wrapper built
// separately in each text arm (value stored before the pushes, the vtable after), `ret 8`.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCNOISEDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERSUBCOMPONENT_NAMED
#include "fable_string.h"
#include "engine/CTCNoiseDef.h"
#pragma optimize("s", on)
#pragma optimize("y", off)
#include "engine/CPersistContext.h"

template void CPersistContext::TransferSubComponent<CTCNoiseDef>(const char* name, CTCNoiseDef& value);
#pragma optimize("y", on)      // the wrapper's virtual functions, which VC7.1 writes at the end of the unit, have no frame (0x00455FA0, 0x00455FA8, 0x00455FB4)
