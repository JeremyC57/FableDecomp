#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "rebuild_abi.h"
#define FABLE_RETAIL_LIBPK_TRACKED_POSITION_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundPosition.h"
int FABLE_FASTCALL operator==(const CSoundPosition& a,const CSoundPosition& b)
{
    return a.Relative==b.Relative && a.Position.X==b.Position.X &&
           a.Position.Y==b.Position.Y && a.Position.Z==b.Position.Z;
}

int main()
{
    union Image { unsigned long align; unsigned char bytes[sizeof(CQuadHolder)]; } image, input;
    for(unsigned i=0;i<8192;++i) {
        memset(&image,0x35,sizeof(image));
        CQuadHolder* h=reinterpret_cast<CQuadHolder*>(image.bytes);
        CSoundPosition& value=h->Value;
        value.Relative=(i&16)!=0;
        value.Position.X=float(i); value.Position.Y=-1; value.Position.Z=2;
        input=image;
        CSoundPosition& other=reinterpret_cast<CQuadHolder*>(input.bytes)->Value;
        if(i&1) other.Relative=!other.Relative;
        if(i&2) other.Position.X+=1;
        if(i&4) other.Position.Y+=1;
        if(i&8) other.Position.Z+=1;
        // Only the three coordinates and relative bit participate in equality.
        memset(input.bytes+13,i,3);
        Image original=input;
        Image expected=image;
        const bool different=(i&15)!=0;
        if(different) memcpy(expected.bytes,input.bytes,sizeof(value));
        assert(h->Set3DPosition(other)==int(different));
        assert(!h->Set3DPosition(other));
        assert(!h->Set3DPosition(value));
        assert(!memcmp(&image,&expected,sizeof(image)));
        assert(!memcmp(&input,&original,sizeof(input)));
    }
    puts("00c345b0_TEST PASS 8192 position comparisons");
    return 0;
}
