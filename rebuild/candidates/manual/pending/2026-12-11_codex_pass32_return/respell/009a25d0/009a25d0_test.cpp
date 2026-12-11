// Included in the font-upload fixture. The rendering boundary after the cache upload is SetVertexFormat.
#include <setjmp.h>
extern "C" {
    void __fastcall RenderOwner(void*,void*,const void*,const void*,float,const void*,unsigned long,const void*);
    unsigned shaderState[512];
    unsigned otherData[16];
    void UnexpectedRenderCall(){abort();}
}
static jmp_buf afterUpload;
static bool preloadResult;
static unsigned preloadCalls,vertexFormatCalls;
static void* fontBank;
static const void* fontText;
static bool __fastcall TestPreload(void* self,void*,const void* text,bool async) {
    check(self==fontBank && text==fontText && async,7);
    ++preloadCalls;return preloadResult;
}
extern "C" void __fastcall AfterCache(void* self,void*,unsigned format) {
    check(self && format==0x144,8);++vertexFormatCalls;longjmp(afterUpload,1);
}
static void exerciseRenderOwner() {
    unsigned manager[32]={0},bank[32]={0},text[2]={0},colour=0xffffffff;
    float pos[3]={1,2,3};void* table[5]={0};table[4]=(void*)TestPreload;
    *(void**)bank=table;fontBank=bank;fontText=text;
    ((void**)systemManagerStorage)[0x84/4]=manager;((unsigned char*)manager)[0x38]=1;
    for(unsigned test=0;test<3;++test) {
        preloadResult=test!=0;initialFlag=updateFlag=test!=1;
        state=0;unsigned before=vertexFormatCalls;
        if(!setjmp(afterUpload))
            RenderOwner(bank,0,text,pos,1.f,&colour,0,0);
        check(vertexFormatCalls==before+unsigned(preloadResult) && state==(test==2?3u:0u),9);
        check(updateFlag==(test==0),10);
    }
}
