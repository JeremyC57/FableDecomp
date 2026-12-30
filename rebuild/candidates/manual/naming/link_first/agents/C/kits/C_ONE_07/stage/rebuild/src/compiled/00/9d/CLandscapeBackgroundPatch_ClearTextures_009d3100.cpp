class CCharString;
#define FABLE_RETAIL_CSMALLVECTOR_CLEAR_OUTOFLINE_ONE
#include "engine/CSmallVector.h"
// Leaf: ?CLandscapeBackgroundPatch_ClearTextures@CLandscapeBackgroundPatch@@QAEPAXH@Z
void __cdecl operator delete(void* block);   // MSVCR71 import thunk 0x00BFE9BC

class CLandscapeBackgroundPatch { public:
  int f0;
  int Parent;
  void* f8;
  CSmallVector<CCharString, 8> inner;
  void* CLandscapeBackgroundPatch_ClearTextures(int flag);
};

void* CLandscapeBackgroundPatch::CLandscapeBackgroundPatch_ClearTextures(int flag)
{
  if (this->f8) {
    operator delete[](this->f8);
    this->f8 = 0;
  }
  this->Parent = 0;
  this->inner.~CSmallVector();
  if (flag & 1) {
    operator delete(this);
  }
  return this;
}
