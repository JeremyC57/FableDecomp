// dynamic initializer for CRetailTree_node0x18 g_tree_013baf00 @ 0x013BAF00 -- builds the red-black head node inline, registers the destructor
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121F430, oracle length 60 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push 0x18 ; call malloc ; mov [0x13baf00],eax ; xor ecx,ecx ; mov [0x13baf04],ecx ; mov byte ptr [eax],cl ; (re-read head) mov [eax+4],ecx ; mov [eax+8],eax ; mov [eax+0Ch],eax ; push offset thunk ; call _atexit ; add esp,8 ; ret
// Compiler-generated `??__E` initializer of one static-storage retail std::map/set: the inline
// default constructor allocates the 0x18-byte head node (malloc @ 0x00BFEA0E), zeroes the size,
// clears the node's colour byte and parent and points left/right at the node itself (head is
// re-read through the global between the stores), then the destructor thunk @ 0x01229E80 is
// registered with _atexit @ 0x004012BC. Named by its address. One of 15 bodies.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_AVOID_REGION_FRAME_PASS29
#include "engine/CTCAvoidRegionExit.h"

std::map<CThing*, float> CTCAvoidRegionExit::DistMap;
