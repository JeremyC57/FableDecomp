#pragma comment(linker, "/alternatename:??4?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEAAV01@ABV01@@Z=@member_vector@12")
#pragma comment(linker, "/alternatename:??4?$vector@UCEntry@CAppearanceModifierGraphics@@V?$allocator@UCEntry@CAppearanceModifierGraphics@@@std@@@std@@QAEAAV01@ABV01@@Z=@copy_graphics@12")
#pragma comment(linker, "/alternatename:??4CDefClassBase@@QAEAAV0@ABV0@@Z=@copy_base@12")
#pragma comment(linker, "/alternatename:@appearance@12=??4CAppearanceModifierDef@@QAEAAV0@ABV0@@Z")
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static unsigned char an[0x70],bn[0x70];
static unsigned step;
static void observe(void* to,const void* from,unsigned offset,unsigned len,unsigned stage){
 if(to!=bn+offset || from!=an+offset || ++step!=stage)exit(1);
 memcpy(to,from,len);
}
extern "C" void* __fastcall copy_base(void* t,void*,const void* s){observe(t,s,0,0x25,1);return t;}
extern "C" void* __fastcall member_vector(void* t,void*,const void* s){observe(t,s,0x28,12,2);return t;}
extern "C" void* __fastcall copy_graphics(void* t,void*,const void* s){observe(t,s,0x34,12,3);return t;}
extern "C" void* __fastcall appearance(void*,void*,const void*);
int main(){for(unsigned k=0;k<64;++k){
 for(unsigned i=0;i<sizeof an;++i)an[i]=(unsigned char)(k+i*17);
 an[0x44]=(unsigned char)(k&1);memset(bn,0x96,sizeof bn);step=0;
 if(appearance(bn,0,an)!=bn || step!=3)return 2;
 for(unsigned j=0;j<sizeof an;++j){bool padding=(j>=0x25 && j<0x28)||(j>=0x45 && j<0x48);if(bn[j]!=(padding?0x96:an[j]))return 3;}
}puts("0045cc04_TEST PASS");return 0;}
