// CEngineLandscapeMeshBuilder::BuildSharedIndexBuffers() -- for every power-of-two patch size 2..16 x 2..16 build the index list into a temporary CArray, copy it into a new 16-bit triangle-strip index buffer and keep it in SharedIndexBuffers[x][y]
// Leaf: ?BuildSharedIndexBuffers@CEngineLandscapeMeshBuilder@@AAEXXZ
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BE3110, 386 bytes, thiscall, plain `ret`; 8-aligned frame (the C2DCoordI[289] local).
// Identity: Ego_r.pdb ?BuildSharedIndexBuffers@CEngineLandscapeMeshBuilder@@AAEXXZ (private); its one callee is BuildSharedIndexBufferGenerationTables 0x00BE2CD0
//   (Ego_r ?BuildSharedIndexBufferGenerationTables@CEngineLandscapeMeshBuilder@@QAEXPAVC2DCoordI@@PAG1JJAAJ@Z).
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 (STLport vector storage), BuildSharedIndexBufferGenerationTables 0x00BE2CD0
//   (body below), operator new 0x00BFEA1A, CEngineResourceManager::GetIndexBufferUsage 0x00B3B060 /
//   GetIndexBufferMemPool 0x00B3B0A0, CIndexBuffer::CIndexBuffer 0x00AC2010 / Lock 0x00AC1FB0 / Unlock 0x00AC1F00; memcpy
//   intrinsic; NEngineInternal::GPResourceManager 0x01436E98.
// The body of BuildSharedIndexBufferGenerationTables stands below as in its own row 0x00BE2CD0 (called out of line in retail; with a declaration
//   alone this function comes out as 401 bytes). /GS: retail's copy has the stack check, this function has no buffer that needs one.
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_GETASCARRAY_START
#include <string.h>
extern "C" void* __cdecl malloc(unsigned int size);   // 0x00BFEA0E
extern "C" void __cdecl free(void* p);                 // 0x00BFEA14
extern "C" void* __cdecl memcpy(void* dst, const void* src, unsigned int size);
#pragma intrinsic(memcpy, memset)
void* __cdecl operator new(unsigned int size);         // 0x00BFEA1A

#include "engine/CArray.h"
#include "engine/C2DCoordI.h"

enum EIndexBufferFormat { };
enum EIndexBufferPool { };
enum EPrimitiveType { };
class CIndexBuffer { public:
    CIndexBuffer(unsigned long size, unsigned long usage, EIndexBufferFormat format, EIndexBufferPool pool, EPrimitiveType type);   // 0x00AC2010
    unsigned char* Lock(unsigned long offset, unsigned long size, unsigned long flags);   // 0x00AC1FB0
    void Unlock();                                                                        // 0x00AC1F00
    void* __vftable;
    unsigned char _pad04[0x10];
};
class CEngineResourceManager { public:
    unsigned long GetIndexBufferUsage();               // 0x00B3B060
    EIndexBufferPool GetIndexBufferMemPool();          // 0x00B3B0A0
};
namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }     // 0x01436E98

class CEngineLandscapeMeshBuilder { public:
    void*         __vftable;
    CIndexBuffer* SharedIndexBuffers[17][17];          // +0x04
    void BuildSharedIndexBufferGenerationTables(C2DCoordI* coords, unsigned short* indices, unsigned short* indices2, long sizeX, long sizeY, long& count);   // 0x00BE2CD0
private:
    void BuildSharedIndexBuffers();                     // Ego_r.pdb: private (AAE)
};

inline void CEngineLandscapeMeshBuilder::BuildSharedIndexBufferGenerationTables(C2DCoordI* verts, unsigned short* tri_striped_indicies,
    unsigned short* tri_list_indicies, long width, long height, long& tri_striped_index_count)
{
    __int64 overflow_check = (__int64)width * height * 6;
    if (overflow_check < 0 || overflow_check > 0x7fffffff)
        return;
    long vertex_id[17][17];
    memset(vertex_id, -1, sizeof(vertex_id));
    CArray<unsigned short> temp_tri_striped_buffer;
    if (tri_striped_indicies == 0) {
        temp_tri_striped_buffer.resize(width * height * 6);
        tri_striped_indicies = temp_tri_striped_buffer.GetAsCArray();
    }
    long ofs_table_x[2][2][3] = { { { 0, 1, 1 }, { 0, 0, 1 } }, { { 0, 1, 0 }, { 1, 0, 1 } } };
    long ofs_table_y[2][2][3] = { { { 0, 0, 1 }, { 0, 1, 1 } }, { { 0, 0, 1 }, { 0, 1, 1 } } };
    long poly_count = 0;
    long vertex_count = 0;
    tri_striped_index_count = 0;
    for (long x = 0; x < width; ++x) {
        for (long y = 0; y < height; ++y) {
            for (long poly_within_quad = 0; poly_within_quad < 2; ++poly_within_quad) {
                long odd_square = (x ^ y) & 1;
                unsigned short poly_verts[3];
                for (long i = 0; i < 3; ++i) {
                    long idx = ofs_table_x[odd_square][poly_within_quad][i] + x;
                    long idy = ofs_table_y[odd_square][poly_within_quad][i] + y;
                    long vert = vertex_id[idx][idy];
                    if (vert < 0) {
                        vert = vertex_count++;
                        verts[vert].X = idx;
                        verts[vert].Y = idy;
                        vertex_id[idx][idy] = vert;
                    }
                    poly_verts[i] = (unsigned short)vert;
                }
                if (tri_list_indicies) {
                    if (poly_within_quad == 1) {
                        tri_list_indicies[poly_count * 3] = poly_verts[0];
                        tri_list_indicies[poly_count * 3 + 1] = poly_verts[1];
                        tri_list_indicies[poly_count * 3 + 2] = poly_verts[2];
                    } else {
                        tri_list_indicies[poly_count * 3 + 1] = poly_verts[0];
                        tri_list_indicies[poly_count * 3] = poly_verts[1];
                        tri_list_indicies[poly_count * 3 + 2] = poly_verts[2];
                    }
                }
                ++poly_count;
                long odd_strip_length = tri_striped_index_count & 1;
                bool needs_order_flip = (poly_within_quad == odd_strip_length);
                if (needs_order_flip) {
                    if (tri_striped_index_count > 3) {
                        tri_striped_indicies[tri_striped_index_count] = tri_striped_indicies[tri_striped_index_count - 1];
                        tri_striped_indicies[tri_striped_index_count + 1] = poly_verts[0];
                        tri_striped_indicies[tri_striped_index_count + 2] = poly_verts[0];
                        tri_striped_indicies[tri_striped_index_count + 3] = poly_verts[0];
                        tri_striped_indicies[tri_striped_index_count + 4] = poly_verts[1];
                        tri_striped_indicies[tri_striped_index_count + 5] = poly_verts[2];
                        tri_striped_index_count += 6;
                    } else {
                        tri_striped_indicies[tri_striped_index_count] = poly_verts[0];
                        tri_striped_indicies[tri_striped_index_count + 1] = poly_verts[0];
                        tri_striped_indicies[tri_striped_index_count + 2] = poly_verts[1];
                        tri_striped_indicies[tri_striped_index_count + 3] = poly_verts[2];
                        tri_striped_index_count += 4;
                    }
                } else {
                    if (tri_striped_index_count > 2 && poly_verts[0] == tri_striped_indicies[tri_striped_index_count - 2] &&
                        poly_verts[1] == tri_striped_indicies[tri_striped_index_count - 1]) {
                        tri_striped_indicies[tri_striped_index_count] = poly_verts[2];
                        tri_striped_index_count += 1;
                    } else if (tri_striped_index_count < 3) {
                        tri_striped_indicies[tri_striped_index_count] = poly_verts[0];
                        tri_striped_indicies[tri_striped_index_count + 1] = poly_verts[1];
                        tri_striped_indicies[tri_striped_index_count + 2] = poly_verts[2];
                        tri_striped_index_count += 3;
                    } else {
                        tri_striped_indicies[tri_striped_index_count] = tri_striped_indicies[tri_striped_index_count - 1];
                        tri_striped_indicies[tri_striped_index_count + 1] = poly_verts[0];
                        tri_striped_indicies[tri_striped_index_count + 2] = poly_verts[0];
                        tri_striped_indicies[tri_striped_index_count + 3] = poly_verts[1];
                        tri_striped_indicies[tri_striped_index_count + 4] = poly_verts[2];
                        tri_striped_index_count += 5;
                    }
                }
            }
        }
    }
}

void CEngineLandscapeMeshBuilder::BuildSharedIndexBuffers()
{
    for (long x = 2; x <= 16; x *= 2) {
        for (long y = 2; y <= 16; y *= 2) {
            CArray<unsigned short> indices(x * y * 12);
            C2DCoordI coords[289];
            long count = 0;
            BuildSharedIndexBufferGenerationTables(coords, indices.GetAsCArray(), 0, x, y, count);
            CIndexBuffer* buffer = new CIndexBuffer(count * 2, NEngineInternal::GPResourceManager->GetIndexBufferUsage(), (EIndexBufferFormat)0x65,
                                                    NEngineInternal::GPResourceManager->GetIndexBufferMemPool(), (EPrimitiveType)5);
            unsigned char* data = buffer->Lock(0, 0, 0);
            memcpy(data, indices.GetAsCArray(), count * 2);
            buffer->Unlock();
            SharedIndexBuffers[x][y] = buffer;
        }
    }
}