// Leaf: ??1CImaAdpcmCodec@@QAE@XZ
// The original SDK destructor has an empty body. The native EH cleanup calls it
// with the same 36-byte codec that the surrounding initializer constructs.
#include "engine/CImaAdpcmCodec.h"
CImaAdpcmCodec::~CImaAdpcmCodec() {}
