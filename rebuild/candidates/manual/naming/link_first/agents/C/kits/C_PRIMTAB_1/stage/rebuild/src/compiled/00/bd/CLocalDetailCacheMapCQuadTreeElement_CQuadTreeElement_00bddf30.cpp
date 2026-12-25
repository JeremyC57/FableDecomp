// CLocalDetailCacheMap::CQuadTreeElement::CQuadTreeElement(CLocalDetailCacheMap*,long,long,long,long) -- initialize a local-detail tree node
// Retail: 0x00BDDF30,119 bytes,thiscall
// Leaf: ??0CQuadTreeElement@CLocalDetailCacheMap@@QAE@PAV1@JJJJ@Z
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_SUBOBJECTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_LOADSTATICCONTENTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_CLEARCACHE
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_OBJECTTYPECOLLECTION
#define FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_RELEASEREQUEST
#include "stlport/fable_containers.h"
#include "engine/CEngineLandscapeMemoryManager.h"
#include "engine/CEngineLandscapeRenderer.h"
#include "engine/CEngineStaticMapFileBlockManager.h"
#include "engine/CLocalDetailCacheMap.h"

inline void __fastcall CLocalDetailCacheMap::CQuadTreeElement::operator delete(void* p, CMovableResource* owner) { NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(p); }
inline void __fastcall CLocalDetailCacheMap::CQuadTreeElement::operator delete(void* p) { operator delete(p, (CMovableResource*)0); }   // both PDBs / FableWin.pdb; expanded in the deleting destructor

CLocalDetailCacheMap::CQuadTreeElement::CQuadTreeElement(CLocalDetailCacheMap* map,long mapx,long mapy,long width,long height)
    : Map(map)
{
    Children[0]=0;
    Children[1]=0;
    Children[2]=0;
    Children[3]=0;
    ObjectCacheGroupCollections=0;
    RenderUpdateNeeded=false;
    MapX=mapx;
    MapY=mapy;
    Width=width;
    Height=height;
    RenderUpdateNeeded=false;
    Loading=false;
    StaticContentsLoaded=false;
    HasDynamicAreasFlag=false;
    MaxFadeDistance=0.0f;
    PrimitiveTypeMask=0;
    BoundingSphere.Center.Initialise(0.0f,0.0f,0.0f);
    BoundingSphere.Radius=0.0f;
    FileBlockPos=0;
    FileBlockSize=0;
    OffsetIntoFileBlock=0;
    PrimitiveTypeMask=0;
}