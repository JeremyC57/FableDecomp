//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   External helper at 0x405ba0: __fastcall(ecx=first, edx=second, stack=third)
//   this comes in ecx (__fastcall)
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/00485b18 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /Gr
// Leaf: ?erase@?$vector@EV?$allocator@E@std@@@std@@QAEPAEPAE0@Z
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22
#define FABLE_RETAIL_STLP_COPY
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#define FABLE_RETAIL_WATER_BYTE_RESIZE_SPELLINGS_PASS29
#define FABLE_RETAIL_WATER_BYTE_ERASE_OWNER_PASS29
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
namespace std {template vector<unsigned char>::iterator vector<unsigned char>::erase(iterator,iterator); }
