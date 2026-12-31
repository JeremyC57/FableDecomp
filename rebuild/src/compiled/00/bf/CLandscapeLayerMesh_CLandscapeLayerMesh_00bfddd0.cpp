// Leaf: ??0CLandscapeLayerMesh@@QAE@PBVCEngineLandscapeMap@@@Z

#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_DELETEINDEXBUFFER
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_DELETEVERTEXBUFFER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPEMESHBUILDER_MAPPINGBLEND
#define FABLE_RETAIL_CLANDSCAPELAYERMESH_MOVABLERESOURCE_ONE
#include "engine/CLandscapeLayerMesh.h"

CLandscapeLayerMesh::CLandscapeLayerMesh(const CEngineLandscapeMap* map)
    : Map(map)
{
    Next = 0;
    VertexCount = 0;
    PolyCountIncDegenerates = 0;
    ForegroundTextureIndex = 0;
    BackgroundTextureIndex = 0;
    BumpMapTextureIndex = 0;
    ForegroundTexture = 0;
    BackgroundTexture = 0;
    BumpMap = 0;
    MappingDirection = (LANDSCAPE_TEXTURE_MAPPING_DIRECTION)0;
    IndexBuffer = 0;
    ForegroundVertexBuffer = 0;
    UsesSharedIndexBuffer = false;
    ForegroundBumpmapTextureMipmapLevel = 0;
    ForegroundTextureMipmapLevel = 0;
    MinTextureMipMap = 0;
    MinBumpMapMipMap = 0;
}
