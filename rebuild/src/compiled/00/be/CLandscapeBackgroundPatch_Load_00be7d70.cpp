// CLandscapeBackgroundPatch::Load(CDataInputStream& stream, float minz, float maxz) -- read one background patch: extents, map position,
// the water-only flag and LOD band; for a land patch the polygon / vertex counts, the texture (DXT1 or the display's best alpha format,
// allocated from the landscape memory manager and streamed into its preallocated surface), the vertex buffer (range-decompressed 16-byte
// records expanded into 0x18-byte background vertices), and either the renderer's shared index buffer (LOD band 1) or an own index buffer
// range-decompressed from the stream; then the four edge strips and, when flagged, the water sub-patch (new on this resource, loaded with
// the patch extents, world position and Z range).
// Leaf: ?Load@CLandscapeBackgroundPatch@@QAE_NAAVCDataInputStream@@MM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BE7D70, 2983 bytes, thiscall, `ret 0Ch`. Names: Ego_r.pdb 009c9ec0 + FableWin.pdb 02cdf860; parameter
//   and local names from FableWin.pdb (stream, minz, maxz; mem_manager, compressed, pixformat, comp_size, saved_vertex_size, uncomp_buffer,
//   comp_buffer, compressor, vertex_stream, verts, vt, ibdata, side, has_water).
// Shape: FableWin 0x02CDF860 statement order. Its debug-only ASSERT(!WaterSubPatch) (DoErrorMessage, 0x02CDFE1A..0x02CDFEF7) has no retail
//   trace and is left out. Both loops stand under the for-scope idiom `if (0) ; else for` (FableWin `xor eax,eax ; je ; jmp` at 0x02CDFB5B and
//   `xor edx,edx ; je ; jmp` at 0x02CDFDC1); it does not change the bytes here. Every CDataInputStream reader is the landed inline (retail
//   expands them all; the ReadWithSrcChunkOverflow calls are their slow paths). CArray<unsigned char>(n) is out of line (0x00514E20); its
//   destructor and resize are the landed STLport inlines (free 0x00BFEA14, _M_fill_insert 0x00485F3A); ~CMemoryDataInputStream is
//   ~CDataStream 0x00993B10.
// Inline accessors: CEngineLandscapeRenderer::GetMemoryManager / GetMeshBuilder, CEngineLandscapeMeshBuilder::GetSharedIndexBuffer,
//   CLandscapeBackgroundTreeNode::PeekMap, CEngineMap::PeekWorldX / PeekWorldY (landed opt-ins); CEngineLandscapeMap::PeekEngineMap
//   (FableWin.pdb 02cb1290 ?PeekEngineMap@CEngineLandscapeMap@@QBEPBVCEngineMap@@XZ, one PDB) and the private
//   CLandscapeBackgroundPatch::PeekWorldX / PeekWorldY (Ego_r 009c5d00 + FableWin 02ce0430: MapX + Parent->PeekMap()->PeekEngineMap()->
//   PeekWorldX(); declared by the landed header, defined inline here as row 0x00BE6880 does; retail 0x00BE88B1..0x00BE88E4 loads the
//   engine map once for both). Spelled through Map directly, VC7.1 loads +0x14 twice (DIFFER(2986v2983)).
// CEngineLandscapeMap has no shared header outside _quarantine/: ruling RN-FIX1-1 option (a), the Ego_r.pdb members up to Map (+0x14) below.
// Header opt-ins (add-only, default-off, this run): CEngineLandscapeMemoryManager::AllocateTexture (Ego_r 009c2da0 + FableWin 02cb7240,
//   retail 0x00BDA470) and CEngineWaterBackgroundSubPatch::operator new(unsigned int, CMovableResource*) (Ego_r 00a4b8a0 + FableWin 02e04ef0,
//   retail 0x00BFD160).
// STLport: the resize / erase / pick-any owner opt-ins are the landed water-load set (row 0x00BFD7C0, compiled /Gr). This TU is not /Gr, so
//   FABLE_RETAIL_GAMEOBJECT_VECTOR_POD_GROW is defined only for its inline FABLE_FASTCALL __copy_trivial (Ego_r / FableWin
//   ?__copy_trivial@std@@YIPAXPBX0PAX@Z, retail 0x00405BA0 is __fastcall): the emitted erase / resize / __copy_trivial copies then read EQ
//   at 0x00485B18 / 0x00486189 / 0x004861DF / 0x00405BA0 (with the cdecl helper the erase copy reads NEQ 34 v 30). Its CThingGameObject
//   specialisations are unreferenced here.
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CDATASTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_ORIGINAL_READ_SCOPE
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CARRAY_GETASCARRAY_START
#define FABLE_RETAIL_CARRAY_SIZE_CTOR_OUTOFLINE
#define FABLE_RETAIL_VECTOR_BYTE_RESIZE_VALUE_OWNER_PASS29
#define FABLE_RETAIL_VECTOR_BYTE_RESIZE_ONE_OWNER_PASS29
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22
#define FABLE_RETAIL_WATER_BYTE_RESIZE_SPELLINGS_PASS29
#define FABLE_RETAIL_STLP_COPY
#define FABLE_RETAIL_GAMEOBJECT_VECTOR_POD_GROW
#define FABLE_RETAIL_WATER_BYTE_ERASE_OWNER_PASS29
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_PASS22_WATER_PATCH_LOAD
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE_LOADFROMDATASTREAM
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GETMESHBUILDER
#define FABLE_RETAIL_CENGINELANDSCAPEMESHBUILDER_GETSHAREDINDEXBUFFER
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_ALLOCATETEXTURE
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CINDEXBUFFER
#define FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_LOAD
#define FABLE_RETAIL_WATER_OCCLUSION_ORIGINAL_CHAIN_PASS22
#define FABLE_RETAIL_CENGINEWATERBACKGROUNDSUBPATCH_VIRTUALS
#define FABLE_RETAIL_CENGINEWATERBACKGROUNDSUBPATCH_CTOR
#define FABLE_RETAIL_CENGINEWATERBACKGROUNDSUBPATCH_NEW
#define FABLE_RETAIL_WATER_SUBPATCH_LOAD_PASS29
#define FABLE_RETAIL_CENGINEMAP_PEEK
#define FABLE_RETAIL_BACKGROUND_VERTEX_HELPERS_PASS28
#define FABLE_RETAIL_LANDSCAPE_BUILD_DEFAULT_SECTION_PASS28
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH_LOAD
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_PASS22
#include "fable_compiler.h"
#include "fable_assert.h"
#include "engine/CDataInputStream.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CArray.h"
#include "engine/CRangeCompressor.h"
#include "engine/CPixelFormat.h"
#include "engine/CDisplayManager.h"
#include "engine/C2DExtentsI.h"
#include "engine/CTexture.h"
#include "engine/EVertexType.h"
#include "engine/EIndexBufferFormat.h"
#include "engine/EPrimitiveType.h"
#include "engine/CEngineLandscapeRenderer.h"
#include "engine/CEngineLandscapeMeshBuilder.h"
#include "engine/CEngineLandscapeMemoryManager.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CVertexBufferWin32.h"
#include "engine/CIndexBuffer.h"
#include "engine/CEngineWaterBackgroundSubPatch.h"
#include "engine/CEngineMap.h"
#include "engine/CLandscapeBackgroundTreeNode.h"
#include "engine/CLandscapePatchTesselator.h"
#include "engine/CLandscapeBackgroundPatch.h"

namespace NEngineInternal {
    extern CDisplayManager* GPDisplayManager;                   // 0x01436E1C
    extern CEngineResourceManager* GPResourceManager;           // 0x01436E98
}

class CEngineLandscapeMap {
public:
    void* __vftable;                                            // +0x00
    CLandscapeBackgroundTreeNode* PatchTree;                    // +0x04
    class CEngineLandscapePatch* Patches;                       // +0x08
    long PatchGridWidth;                                        // +0x0c
    long PatchGridHeight;                                       // +0x10
    const CEngineMap* PeekEngineMap() const { return Map; }
    CEngineMap* Map;                                            // +0x14
};

inline long CLandscapeBackgroundPatch::PeekWorldX() const
{
    return MapX + Parent->PeekMap()->PeekEngineMap()->PeekWorldX();
}
inline long CLandscapeBackgroundPatch::PeekWorldY() const
{
    return MapY + Parent->PeekMap()->PeekEngineMap()->PeekWorldY();
}

bool CLandscapeBackgroundPatch::Load(CDataInputStream& stream, float minz, float maxz)
{
    CEngineLandscapeMemoryManager* mem_manager = NEngineInternal::GPLandscapeRenderer->GetMemoryManager();
    MinZ = minz;
    MaxZ = maxz;
    Width = stream.ReadUWORD();
    Height = stream.ReadUWORD();
    MapX = stream.ReadUWORD();
    MapY = stream.ReadUWORD();
    WaterOnlyPatch = stream.ReadEBOOL();
    LODBand = stream.ReadUBYTE();
    if (!WaterOnlyPatch) {
        PolyCountIncDegenerates = stream.ReadUWORD();
        VertexCount = stream.ReadUWORD();
        TextureWidthNeeded = stream.ReadUBYTE();
        TextureHeightNeeded = stream.ReadUBYTE();
        bool compressed = stream.ReadEBOOL();
        CPixelFormat pixformat;
        if (compressed)
            pixformat.Initialise(D3DFMT_DXT1);
        else
            NEngineInternal::GPDisplayManager->GetBestAlphaTextureFormat(16, pixformat);
        Texture = mem_manager->AllocateTexture(this, C2DExtentsI(TextureWidthNeeded, TextureHeightNeeded), 1, pixformat, 0, false);
        if (!Texture)
            return false;
        Texture->LoadFromDataStreamToPreallocatedSurface(stream);
        VertexBuffer = mem_manager->AllocateVertexBuffer(this, VERTEX_NULL, VertexCount, sizeof(CTVertexLandscapeBackground),
                                                         NEngineInternal::GPResourceManager->GetVertexBufferUsage());
        if (!VertexBuffer)
            return false;
        long comp_size = stream.ReadSLONG();
        long saved_vertex_size = 16;
        CArray<unsigned char> uncomp_buffer(VertexCount * saved_vertex_size);
        CArray<unsigned char> comp_buffer(comp_size);
        stream.Read(comp_buffer.GetAsCArray(), comp_size);
        CRangeCompressor compressor;
        compressor.Decompress(comp_buffer.GetAsCArray(), VertexCount, saved_vertex_size, uncomp_buffer.GetAsCArray());
        CMemoryDataInputStream vertex_stream(uncomp_buffer.GetAsCArray(), uncomp_buffer.size());
        CTVertexLandscapeBackground* verts = (CTVertexLandscapeBackground*)VertexBuffer->Lock(0, 0, 0);
        if (0) ; else for (long vt = 0; vt < VertexCount; vt++) {
            verts[vt].X = vertex_stream.ReadUWORD();
            verts[vt].Y = vertex_stream.ReadUWORD();
            verts[vt].Z = vertex_stream.ReadFloat();
            SetTargetVertexNormal(verts[vt], vertex_stream.ReadULONG());
            verts[vt].U1 = (unsigned char)vertex_stream.ReadUWORD();
            verts[vt].V1 = (unsigned char)vertex_stream.ReadUWORD();
        }
        VertexBuffer->Unlock();
        SharedIndexBuffer = (LODBand == 1);
        if (SharedIndexBuffer) {
            IndexBuffer = NEngineInternal::GPLandscapeRenderer->GetMeshBuilder().GetSharedIndexBuffer(Width, Height);
        } else {
            IndexBuffer = mem_manager->AllocateIndexBuffer(this, PolyCountIncDegenerates * 6,
                                                           NEngineInternal::GPResourceManager->GetIndexBufferUsage(), IB_FORMAT_16, PT_TRIANGLE_LIST);
            if (!IndexBuffer)
                return false;
            unsigned char* ibdata = IndexBuffer->Lock(0, 0, 0);
            comp_size = stream.ReadSLONG();
            comp_buffer.resize(comp_size);
            stream.Read(comp_buffer.GetAsCArray(), comp_size);
            compressor.Decompress(comp_buffer.GetAsCArray(), PolyCountIncDegenerates * 3, 2, ibdata);
            IndexBuffer->Unlock();
        }
    }
    if (0) ; else for (long side = 0; side < 4; side++) {
        if (!EdgeStrips[side].Load(stream, this))
            return false;
    }
    bool has_water = stream.ReadEBOOL();
    if (has_water) {
        WaterSubPatch = new (this) CEngineWaterBackgroundSubPatch(Parent->PeekMap());
        if (!WaterSubPatch)
            return false;
        if (!WaterSubPatch->Load(stream, Width, Height, PeekWorldX(), PeekWorldY(), MinZ, MaxZ))
            return false;
    }
    return true;
}
