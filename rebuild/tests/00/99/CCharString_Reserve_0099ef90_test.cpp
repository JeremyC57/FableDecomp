#include <stdio.h>
#include <stdlib.h>
struct D { unsigned room; };
struct S { D* data; };
static int calls;
static D old,owned;
static S text;
static bool shared_text;
static unsigned seen;
static void require(bool b){if(!b)exit(4);}
extern "C" void __fastcall take_copy(S* s){
    require(s==&text && calls==0);++calls;
    if(!s->data||shared_text)s->data=&owned;
}
extern "C" void __fastcall extend(D* self,void*,unsigned n){
    require(calls==1 && self==text.data); ++calls;seen=n;self->room=n;
}
extern "C" void __fastcall reserve_text(S*,void*,long);
#pragma comment(linker,"/alternatename:@reserve_text@12=?Reserve@CCharString@@QAEXJ@Z")
#pragma comment(linker,"/alternatename:?MakeOwnCopyOfDataOrEmptyString@CCharString@@IAEXXZ=@take_copy@4")
#pragma comment(linker,"/alternatename:?ExtendData@?$CBasicString@D@@IAEXK@Z=@extend@12")
int main(){
    unsigned cases=0;
    const unsigned sizes[]={0,1,2,31,32768,0x7fffffff,0x80000000u,0xffffffffu};
    for(unsigned mode=0;mode<3;++mode)for(unsigned i=0;i<sizeof sizes/sizeof *sizes;++i) {
        old.room=3;owned.room=9;calls=0;seen=0;
        text.data=mode==0?0:&old;shared_text=mode==1;
        reserve_text(&text,0,(long)sizes[i]);
        require(calls==2 && seen==sizes[i] && text.data==(mode==2?&old:&owned));
        require(text.data->room==sizes[i] && (mode==2||old.room==3));++cases;
    }
    printf("0099ef90_TEST PASS %u reserve cases\n",cases);
    return 0;
}
