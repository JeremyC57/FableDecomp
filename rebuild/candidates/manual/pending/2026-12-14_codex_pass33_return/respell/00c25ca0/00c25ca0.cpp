// Leaf: ??1CSampleRef@@QAE@XZ
// Flags: /O2 /Oy /W3
// Descriptive: 00C207F0 and the unwind of 00C21BA0 both destroy the sample member at +0x18.
#include "libpk/CSampleRef.h"
CSampleRef::~CSampleRef() {}
