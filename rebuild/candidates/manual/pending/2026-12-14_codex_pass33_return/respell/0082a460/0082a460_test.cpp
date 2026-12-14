#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CMINIMAPDISPLAY
#define FABLE_RETAIL_CMINIMAPDISPLAY_ADDMARKER
#define FABLE_RETAIL_CMINIMAPDISPLAY_HP26_DECLS
#define FABLE_RETAIL_CMINIMAPDISPLAY_DRAWMARKERS
#define FABLE_RETAIL_CMINIMAPDISPLAY_GETDRAWPOSITION
#define FABLE_RETAIL_CREGIONMINIMAP
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CFADEINFADEOUTBASE_OPEN
#define FABLE_RETAIL_CFADEINFADEOUTBASE_HP29_INLINE_CTOR
#ifdef FABLE_TEST_REAL_POINTERS
#define FABLE_RETAIL_STLP_VECTOR_N_OUTOFLINE
#endif
#define FABLE_RETAIL_MINIMAP_DISPLAY_LIFETIME_PASS33
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30
#define FABLE_RETAIL_PROJECTILE_COUNTED_RELEASE_PASS30
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_MORPHING_SPRITE_DRAW_PASS29
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE
#define FABLE_RETAIL_MINIMAP_THEME_GRID_PASS31
#include "fable_compiler.h"
#include "engine/CThing.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CRGBColour.h"
#include "engine/CMinimapData.h"
#include "engine/CMiniMapDisplay.h"

static unsigned regions,displays;
CSurface::~CSurface(){abort();}
void CTexture::Uninitialise(){abort();}
CBaseClass::CBaseClass(){}
CBaseClass::~CBaseClass(){}
CBaseClassNonCopyable::CBaseClassNonCopyable(){}
CBaseClassNonCopyable::~CBaseClassNonCopyable(){}
CBaseIntelligentPointer::CBaseIntelligentPointer():PData(0){}
CBaseIntelligentPointer::~CBaseIntelligentPointer(){assert(!PData);}
CRegionMinimap::CRegionMinimap(){++regions;}
CRegionMinimap::~CRegionMinimap(){--regions;}
CMiniMapDisplay::~CMiniMapDisplay(){++displays;}
static unsigned word(const unsigned char* p,int offset){
    unsigned n;
    memcpy(&n,p+offset,4);
    return n;
}
int main(){
#ifndef FABLE_TEST_REAL_POINTERS
    {std::vector<CEnginePrimitiveHandle> handles(1u);assert(handles.size()==1);}
#endif
    for(unsigned trial=0;trial<4096;++trial){
        union { double align; unsigned char bytes[sizeof(CMiniMapDisplay)+8]; } memory;
        unsigned char mark=static_cast<unsigned char>((trial%255)+1);
        memset(memory.bytes,mark,sizeof(memory.bytes));
        CMiniMapDisplay* display=(trial&1)?new CMiniMapDisplay:new(memory.bytes) CMiniMapDisplay;
        CBaseClass* base=display;
        unsigned char* p=reinterpret_cast<unsigned char*>(display);
        assert(regions==1 && displays==trial);
        assert(sizeof(*display)==192);
        unsigned first=word(p,4);
        assert(first && word(p,8)==first+8 && word(p,12)==first+8);
        assert(!word(reinterpret_cast<const unsigned char*>(first),4));
        for(unsigned j=16;j<32;j+=4)assert(!word(p,j));
        unsigned node=word(p,32);
        assert(node);
        assert(word(reinterpret_cast<const unsigned char*>(node),0)==node);
        assert(word(reinterpret_cast<const unsigned char*>(node),4)==node);
        assert(!p[36] && !p[48] && !p[49] && !word(p,52) && !word(p,56));
        assert(word(p,60)==0xff000000u);
        for(unsigned k=64;k<84;k+=4)assert(!word(p,k));
        assert(!word(p,184) && !p[188]);
        if(trial&1)delete base;
        else base->~CBaseClass();
        for(int i=192;i<200;++i)assert(memory.bytes[i]==mark);
        assert(!regions && displays==trial+1);
    }
    puts("0082a460_TEST PASS 4096 minimap lifetimes");
    return 0;
}
