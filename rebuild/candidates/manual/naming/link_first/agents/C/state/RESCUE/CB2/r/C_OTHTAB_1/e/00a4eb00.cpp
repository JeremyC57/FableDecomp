// C3DAnimationStats::C3DAnimationStats() / ~C3DAnimationStats() -- length, flags, movement and timing events of one animation
// Leaf: ??0C3DAnimationStats@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1). This file is the unit of
//   0x00A4EB00 C3DAnimationStats()    79 bytes
//   0x00A4EB50 ~C3DAnimationStats()   83 bytes
// and the constructor emits the deleting destructor 0x00A555A0 (30 bytes). The rows 0x00A4EB50 and 0x00A555A0 only include this file.
// Class table 0x0129D514, 7 slots. The type (+0x08) is not set by the constructor in retail.
// The calls inside: malloc 0x00BFEA0E and free 0x00BFEA14 (the head node of the event map), _Rb_tree::_M_erase 0x00A54240.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DVECTOR_CLEAR
#define FABLE_RETAIL_C3DANIMATIONSTATS_MOVEMENTVECTOR
#define FABLE_RETAIL_C3DANIMATIONSTATS_TIMINGEVENTS
#include "engine/C3DVector.h"
#include "engine/C3DAnimationStats.h"

C3DAnimationStats::C3DAnimationStats()
{
    LoopFlag = false;
    Duration = 0.0f;
    MovementFlag = false;
    MovementVector.Clear();
}

C3DAnimationStats::~C3DAnimationStats()                                                            // 0x00A4EB50
{
}
