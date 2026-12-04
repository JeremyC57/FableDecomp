#pragma comment(linker,"/alternatename:?Draw2DTexture@CRenderManager2D@@QAE_NABVC2DBoxF@@ABVCRGBColour@@AAVCTexture@@K@Z=@draw@24")
#pragma comment(linker,"/alternatename:?GPCamera@NEngineInternal@@3PAVCEngineCamera@@A=_game_camera")
#pragma comment(linker,"/alternatename:?GPDisplayManager@NEngineInternal@@3PAVCDisplayManager@@A=_display_manager")
#pragma comment(linker,"/alternatename:?GPRenderManager@NEngineInternal@@3PAVCRenderManager@@A=_render_manager")
#pragma comment(linker,"/alternatename:?RefreshD3DTransforms@CEngineCamera@@QAEXXZ=@refresh@4")
#pragma comment(linker,"/alternatename:?RestoreCaptureBlock@CRenderStateManager@@QAEXXZ=@restore@4")
#pragma comment(linker,"/alternatename:?SetRenderTargetAsBackScreen@CDisplayManager@@QAE_NXZ=@back_screen@4")
#pragma comment(linker,"/alternatename:?StateManager@CRenderStateCaptureBlock@@0PAVCRenderStateManager@@A=_state_manager")
#pragma comment(linker,"/alternatename:?gShowShadowBuffer@@3_NA=_show_shadow")
#pragma comment(linker,"/alternatename:@test_method@12=?PostLayerRender@CEngineShadowRenderer@@UAEXABVCEngineComponentRenderParams@@@Z")
#include <stdlib.h>
extern "C" void unused_dependency(){abort();}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned long renderer[0x340/4];
static unsigned char display,camera,state,render;
extern "C" {
void* display_manager=&display;void* game_camera=&camera;void* state_manager=&state;void* render_manager=&render;
bool show_shadow;
}
static unsigned mutate,count;static char calls[8];
static void check(bool x){if(!x)exit(1);}
static void event(char ch){check(count<7);calls[count++]=ch;calls[count]=0;}
extern "C" bool __fastcall back_screen(void* p){check(p==&display);event('B');return true;}
extern "C" void __fastcall refresh(void* p){check(p==&camera);event('F');}
extern "C" void __fastcall restore(void* p){check(p==&state);event('R');if(mutate)show_shadow=true;}
extern "C" bool __fastcall draw(void* p,void*,const float* box,const unsigned* rgb,void* tex,unsigned flags) {
    check(p==&render && box[0]==1000 && box[1]==1000 && box[2]==20000 && box[3]==20000 && *rgb==0xffffffff && tex==(char*)renderer+0x318 && !flags);event('D');return true;
}
extern "C" void __fastcall test_method(void*,void*,const unsigned*);
int main(){
    for(unsigned tech=0;tech<3;++tech)for(unsigned layer=0;layer<4;++layer)for(unsigned show=0;show<2;++show)for(mutate=0;mutate<2;++mutate){
        memset(renderer,0,sizeof renderer);count=0;calls[0]=0;renderer[0x334/4]=tech;((unsigned char*)renderer)[0x24c]=17;show_shadow=show!=0;
        unsigned params[3]={0,layer,0};test_method(renderer,0,params);bool active=tech&&layer==2,visible=show||(active&&mutate);
        check(!strcmp(calls,active?(visible?"BFRD":"BFR"):(visible?"D":"")) && ((unsigned char*)renderer)[0x24c]==(active?0:17));
    }
    puts("00b4d2c0_TEST PASS");return 0;
}
