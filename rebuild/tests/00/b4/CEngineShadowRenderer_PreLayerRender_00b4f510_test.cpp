#pragma comment(linker,"/alternatename:?ClearRenderTarget@CDisplayManager@@QAEXABVCRGBColour@@K@Z=@clear_target@16")
#pragma comment(linker,"/alternatename:?GPDisplayManager@NEngineInternal@@3PAVCDisplayManager@@A=_display_manager")
#pragma comment(linker,"/alternatename:?GPRenderManager@NEngineInternal@@3PAVCRenderManager@@A=_render_manager")
#pragma comment(linker,"/alternatename:?GPShaderRenderManager@NEngineInternal@@3PAVCShaderRenderManager@@A=_shader_manager")
#pragma comment(linker,"/alternatename:?GPShadowRenderer@NEngineInternal@@3PAVCEngineShadowRenderer@@A=_shadow_renderer")
#pragma comment(linker,"/alternatename:?GetDimensions@CTexture@@QBE?AVC2DExtentsI@@K@Z=@dimensions@16")
#pragma comment(linker,"/alternatename:?SetAWindow@CRenderManagerCore@@QAEXABVC2DBoxF@@@Z=@set_window@12")
#pragma comment(linker,"/alternatename:?SetProjectionTransform@CShaderRenderManager@@QAEXABVCMatrix4x4@@@Z=@set_projection@12")
#pragma comment(linker,"/alternatename:?SetRenderTarget@CDisplayManager@@QAE_NAAVCRenderTarget@@@Z=@set_target@12")
#pragma comment(linker,"/alternatename:?SetViewTransform@CShaderRenderManager@@QAEXABVCMatrix3x4@@@Z=@set_view@12")
#pragma comment(linker,"/alternatename:?StateManager@CRenderStateCaptureBlock@@0PAVCRenderStateManager@@A=_state_manager")
#pragma comment(linker,"/alternatename:@test_method@12=?PreLayerRender@CEngineShadowRenderer@@UAEXABVCEngineComponentRenderParams@@@Z")
#include <stdlib.h>
extern "C" void unused_dependency(){abort();}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned long renderer_words[0x340/4], state_words[0x4000/4];
static unsigned char display,shader;
extern "C" {
void* state_manager=state_words;
void* render_manager=state_words;
void* display_manager=&display;
void* shader_manager=&shader;
void* shadow_renderer=renderer_words;
}
static unsigned width,height,technique;
static char calls[16];static unsigned count;
static void check_at(bool value,int line){if(!value){printf("line %d, technique %u, calls %s\n",line,technique,calls);exit(1);}}
#define check(x) check_at((x),__LINE__)
static void event(char code){check(count<sizeof(calls)-1);calls[count++]=code;calls[count]=0;}
extern "C" bool __fastcall set_target(void* self,void*,void* target){
    check(self==&display && target==(char*)renderer_words+0x2c4);event('T');return true;
}
extern "C" void __fastcall clear_target(void* self,void*,const unsigned* colour,unsigned flags){
    check(self==&display && *colour==0xffffffff && flags==(technique==1?1u:5u));event('C');
}
extern "C" unsigned* __fastcall dimensions(void* self,void*,unsigned* result,unsigned mip){
    check(self==(char*)renderer_words+0x2e8 && !mip);result[0]=width;result[1]=height;event('D');return result;
}
extern "C" void __fastcall set_window(void* self,void*,const float* box){
    check(self==render_manager && box[0]==0 && box[1]==0 && box[2]==(float)width && box[3]==(float)height);event('W');
}
extern "C" void __fastcall set_view(void* self,void*,const float* matrix){
    check(self==&shader);for(unsigned i=0;i<12;++i)check(matrix[i]==(i==0||i==4||i==8?1.0f:0.0f));event('V');
}
extern "C" void __fastcall set_projection(void* self,void*,const void* matrix){
    check(self==&shader && matrix==(char*)renderer_words+0x4c);event('P');
}
extern "C" void __fastcall test_method(void*,void*,const unsigned*);
int main(){
    for(technique=0;technique<4;++technique)for(unsigned layer=0;layer<5;++layer)for(unsigned variant=0;variant<4;++variant){
        memset(state_words,0,sizeof state_words);memset(renderer_words,0,sizeof renderer_words);memset(calls,0,sizeof calls);count=0;
        state_words[0x2814/4]=1;renderer_words[0x334/4]=technique;
        renderer_words[0x250/4]=variant&1?0x3e000000:0;renderer_words[0x254/4]=variant&2?0x40000000:0;
        width=variant&1?0x80000100:256;height=variant&2?65535:128;unsigned params[3]={0,layer,0};test_method(renderer_words,0,params);
        bool active=technique&&layer==2;check(!strcmp(calls,active?"TCDDWVP":""));
        check(((unsigned char*)renderer_words)[0x24c]==active);
        if(active){check(state_words[0x2814/4]==2 && state_words[0x2b64/4]==renderer_words[0x250/4] && state_words[0x2b78/4]==renderer_words[0x254/4]);}
    }
    puts("00b4f510_TEST PASS");return 0;
}
