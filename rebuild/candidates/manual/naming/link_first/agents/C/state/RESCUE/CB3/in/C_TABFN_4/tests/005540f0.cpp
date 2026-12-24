#include "rebuild_abi.h"
#include <cstdio>
struct CMorphingSprite;
static int g_based_5540f0=0;
extern "C" void FABLE_FASTCALL SpriteInitialise_5540f0(CMorphingSprite *sprite){ g_based_5540f0=1; }
struct CMorphingSprite { char pad00[0x198]; long SpriteGraphicIndex; void Initialise(); };
void CMorphingSprite::Initialise(){ SpriteInitialise_5540f0(this); SpriteGraphicIndex=0; }
int main(){
    CMorphingSprite s; s.SpriteGraphicIndex=5; s.Initialise();
    if(s.SpriteGraphicIndex!=0||!g_based_5540f0){std::printf("BAD\n");return 1;}
    std::printf("MEMCLEAR_OK\n"); return 0;
}