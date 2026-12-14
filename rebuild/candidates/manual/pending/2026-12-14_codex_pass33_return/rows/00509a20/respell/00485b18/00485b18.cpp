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
