#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_C3DVECTOR
#include "engine/C3DVector.h"
namespace NParticleEngine {
class CParticleEmitter {
public:
    C3DVector GetCurrentPos() const;
};
}
int main()
{
    unsigned long storage[0x16c/4], before[0x16c/4];
    for (unsigned seed=0;seed<8192;++seed) {
      for(unsigned i=0;i<sizeof(storage)/sizeof(storage[0]);++i)
          storage[i]=0x3f000000u+(seed*971u+i*113u)%0x007fffffu;
      float source[3]={int(seed%41)-20.5f,int((seed*5)%63)-12.75f,int((seed*7)%97)-48.125f};
      std::memcpy(reinterpret_cast<char*>(storage)+0xd4,source,sizeof(source));
      std::memcpy(before,storage,sizeof(before));
      const NParticleEngine::CParticleEmitter& emitter=*reinterpret_cast<const NParticleEngine::CParticleEmitter*>(storage);
      C3DVector pos=emitter.GetCurrentPos();
      assert(pos.X==source[0]&&pos.Y==source[1]&&pos.Z==source[2]);
      pos.X+=1;assert(!std::memcmp(before,storage,sizeof(before)));
    }
    std::puts("8192 translation and aliasing cases");
    std::puts("006e1b10_TEST PASS");
    return 0;
}
