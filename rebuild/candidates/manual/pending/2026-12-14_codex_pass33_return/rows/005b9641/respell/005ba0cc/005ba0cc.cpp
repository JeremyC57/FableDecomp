// Leaf: ??1?$CCountedPointer@$$CBVC3DSkeletalMorph@@@@QAE@XZ
// Flags: /O2 /Oy /Gr /Os
#include "engine/CCountedPointer.h"
class C3DSkeletalMorph;
template CCountedPointer<const C3DSkeletalMorph>::~CCountedPointer();
