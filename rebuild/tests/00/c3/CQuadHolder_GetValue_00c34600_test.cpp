#include <cassert>
#include <cstdio>
#include <cstring>
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundPosition.h"
CSoundPosition::CSoundPosition() : Relative(false) {}
int main() {
    const unsigned long patterns[]={0,0x80000000ul,0x3f800000ul,0xbf800000ul,0x7f800000ul,0x7fc12345ul,1};
    unsigned count=0;
    for (int x=0;x<7;++x) for(int y=0;y<7;++y) for(int z=0;z<7;++z) for(int flag=0;flag<2;++flag) {
        CQuadHolder holder;
        std::memcpy(&holder.Value.Position.X,&patterns[x],sizeof(float));
        std::memcpy(&holder.Value.Position.Y,&patterns[y],sizeof(float));
        std::memcpy(&holder.Value.Position.Z,&patterns[z],sizeof(float));
        holder.Value.Relative=flag!=0;
        CSoundPosition copy=holder.GetValue();
        assert(!std::memcmp(&copy.Position,&holder.Value.Position,sizeof(C3DVector)));
        assert(copy.Relative==holder.Value.Relative);
        copy.Relative=!copy.Relative;
        assert(holder.Value.Relative==(flag!=0));
        ++count;
    }
    assert(count==686);
    std::puts("00c34600_TEST PASS 686");return 0;
}
