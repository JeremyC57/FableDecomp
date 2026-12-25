// Leaf: ??1CMovie@NUISystem@@UAE@XZ
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CMOVIE
#define FABLE_RETAIL_CMOVIE_MEMBERS
#define FABLE_RETAIL_CMOVIE_FORWARDS
#define FABLE_RETAIL_CMOVIE_OVERRIDES
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CMOVIE_FREETEXTURES
#define FABLE_RETAIL_CVIDEOSYS
#include "engine/CMovie.h"
#include "engine/CVideoSys.h"
extern CVideoSys* g_pVideoSys;                              // 0x013B8ABC
namespace NUISystem {
CMovie::~CMovie()
{
    Handle.Clear();
    if (PParentViewport)
        PParentViewport->ClearHandle();
    if (PlayingMovie == this) {
        if (Playing)
            g_pVideoSys->Close();
        PlayingMovie = 0;
        FreeTextures();
        delete g_pVideoSys;
        g_pVideoSys = 0;
    }
}
}
