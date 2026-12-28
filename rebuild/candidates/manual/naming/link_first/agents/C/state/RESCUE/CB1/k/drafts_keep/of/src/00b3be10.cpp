// CEngineResourceManager::BuildAlphaStippleTexture(long,CArray<unsigned char>&) -- generates wrapped-density-ordered alpha dither texture
// Leaf: ?BuildAlphaStippleTexture@CEngineResourceManager@@AAEXJAAV?$CArray@E@@@Z
// Flags: /Gr
//   (the PDB names of the engine's free functions have it, ?GFRandom@@YIKKPAK@Z; without it the copies of 0x00485B6C and 0x00485F3A
//   push the arguments of std::__copy_trivial, where Fable.exe has them in ecx and edx, 0x00485BA3)
// Inline-budget: size and inline_depth regions of the shared STLport headers -- they give the copies in this object the bytes of their homes; this function has
//   its 1684 bytes with and without each. FABLE_RETAIL_STLP_ANIMATION_BYTE_VECTOR_OWNERS: vector<unsigned char>::_M_insert_overflow 0x00485B6C, _M_fill_insert
//   0x00485F3A, resize 0x00486189 and 0x004861DF (without it 218, 289, 85 and 25 bytes); FABLE_RETAIL_STLP_BYTE_VECTOR_OWNERS_CALLED_COPY: the called
//   std::__copy_trivial in the first two (without it 170 and 201 bytes); FABLE_RETAIL_STLP_BOOL_VECTOR_SIZE_OWNERS_PASS26 and FABLE_RETAIL_VERTEX_BLOCK_BOOL_FILL_PASS30:
//   vector<bool>(n, x) 0x00451583 and _Vector_base<bool> 0x00450CCC; FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26: vector<long>::push_back 0x00485FF3.
//   No inliner flag builds one function for size inside a unit built for speed.
// GFRandom: Ego_r 0x004183C0 / FableWin ?GFRandom@@YIKKPAK@Z, inline here (retail 0x00B3BE92 expands the recurrence; an
// out-of-line copy is 0x004CDAE0); GFROR13 ?GFROR13@@YIJK@Z 0x00497890 stays a call. Same local definition as the landed rows.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_ERRORCALLBACK
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CFILEDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_FILE_DATA_OUTPUT_STREAM
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_BYTE_VECTOR_ERASE_OWNER
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_VERTEX_BLOCK_BOOL_FILL_PASS30
#define FABLE_RETAIL_STLP_BOOL_VECTOR_SIZE_OWNERS_PASS26
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE_LOCK
#define FABLE_RETAIL_CTEXTURE_SIZED
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_CSURFACE_AUTOSWIZZLE
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_STIPPLE
#define FABLE_RETAIL_C2DVECTOR
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_STLP_ANIMATION_BYTE_VECTOR_OWNERS
#include "stlport/fable_animation_byte_vector_owners.h"
#include "fable_string.h"
#include "engine/CAFile.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CFileDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CFileDataOutputStream.h"
#include "engine/CArray.h"
#include "engine/C2DExtentsI.h"
#include "engine/CPixelFormat.h"
#include "engine/CSurfaceLockedRect.h"
#include "engine/CSurface.h"
#include "engine/CTexture.h"
#include "engine/CEngineResourceManager.h"
#include "engine/C2DVector.h"
#include "engine/GFRandom.h"
#include <stdlib.h>

namespace std { template <> void vector<CTexture, allocator<CTexture> >::resize(size_type); template <> void vector<unsigned long, allocator<unsigned long> >::resize(size_type, const unsigned long&); }   // 0x0049B7F0, called out of line; its body has the two-argument resize inline

#ifndef min
#define min(a,b) (((a)<(b))?(a):(b))
#endif

void CEngineResourceManager::BuildAlphaStippleTexture(long size,CArray<unsigned char>&buffer)
{
 CArray<long> point_order_list;
 for(long p=0;p<size*size;++p)point_order_list.push_back(p);
 unsigned long seed=0;
 for(long p=0;p<size*size;++p)std::swap(point_order_list[p],point_order_list[GFRandom(size*size,&seed)]);
 float max_density=0.0f;
 for(long sy=0;sy<size;++sy)for(long sx=0;sx<size;++sx)if(sx||sy){
  C2DVector dist((float)min(min(labs(-sx),labs(-sx+size)),labs(-sx-size)),(float)min(min(labs(-sy),labs(-sy+size)),labs(-sy-size)));
  max_density+=1.0/(dist.GetSquaredMagnitude()*dist.GetSquaredMagnitude());
 }
 CArray<bool>global_point_mask(point_order_list.size(),false);
 CArray<long>point_list;
 float density_step=max_density*0.125f;
 for(float density_threshold=density_step;density_threshold<max_density+density_step*2;density_threshold+=density_step){
  CArray<bool>section_point_mask(point_order_list.size(),false);
  for(long n=0;n<8;++n){
   for(long rp=0;rp<point_order_list.size();++rp){
    long src_point=point_order_list[rp];
    if(!global_point_mask[src_point]){
     long x=src_point%size,y=src_point/size;
     float total_density=0.0f;
     for(long p=0;p<global_point_mask.size();++p){
      if(src_point!=p&&(global_point_mask[p]!=false||section_point_mask[p]!=false)){
       long sx=p%size,sy=p/size;
       C2DVector dist((float)min(min(labs(x-sx),labs(x-sx+size)),labs(x-sx-size)),(float)min(min(labs(y-sy),labs(y-sy+size)),labs(y-sy-size)));
       float density=1.0/(dist.GetSquaredMagnitude()*dist.GetSquaredMagnitude());total_density+=density;
       if(total_density>density_threshold)break;
      }
     }
     if(total_density<density_threshold)section_point_mask[src_point]=true;else section_point_mask[src_point]=false;
    }
   }
  }
  for(long p=0;p<point_order_list.size();++p){long point=point_order_list[p];if(section_point_mask[point]){global_point_mask[point]=true;point_list.push_back(point);}}
 }
 buffer.resize(size*size);
 for(long p=0;p<point_list.size();++p){long point=point_list[p];long sx=point%size,sy=point/size;long alpha=min(p*255/point_list.size()+1,255UL);buffer[sy*size+sx]=(unsigned char)alpha;}
}

void CEngineResourceManager::BuildHWStipplePatterns(const CArray<unsigned char>& stipple)
{
    HWInverseStipplePatterns.resize(0x2000, 0);
    for (long level = 0; level < 256; ++level) {
        for (long row = 0; row < 32; ++row) {
            unsigned long bits = 0;
            for (long column = 0; column < 32; ++column) {
                if (stipple[row * 32 + column] <= level + 1)
                    bits |= 1 << (31 - column);
            }
            HWInverseStipplePatterns[level * 32 + 31 - row] =
                (((bits & 0x00ff0000) | (bits >> 16)) >> 8) | (((bits & 0x0000ff00) | (bits << 16)) << 8);
        }
    }
}

void CEngineResourceManager::SetupAlphaStippleTexture(bool rebuild)
{
    // The four 2x2 ordered-dither patterns, one ARGB texel per dword (retail .rdata 0x012A1BB0, only read here).
    static const unsigned long DitherPatterns[4][4] = {
        { 0x06060606, 0x02020202, 0x00000000, 0x04040404 },
        { 0x02020202, 0x06060606, 0x04040404, 0x00000000 },
        { 0x00000000, 0x04040404, 0x06060606, 0x02020202 },
        { 0x04040404, 0x00000000, 0x02020202, 0x06060606 },
    };
    CArray<unsigned char> stipple(0x1000);
    CPixelFormat format(8, 8, 8, 8);
    StipleFadeTexture.Initialise(C2DExtentsI(32, 32), 1, format, 0, SURFACE_POOL_MANAGED, false, false);
    DitherTextureList.resize(4);
    for (unsigned long i = 0; i < DitherTextureList.size(); ++i) {
        DitherTextureList[i].Initialise(C2DExtentsI(2, 2), 1, format, 0, SURFACE_POOL_MANAGED, false, false);
        CSurfaceLockedRect rect = DitherTextureList[i].Lock(0, 0);
        ((unsigned long*)rect.PMem)[0] = DitherPatterns[i][0];
        ((unsigned long*)rect.PMem)[1] = DitherPatterns[i][1];
        ((unsigned long*)(rect.PMem + rect.Pitch))[0] = DitherPatterns[i][2];
        ((unsigned long*)(rect.PMem + rect.Pitch))[1] = DitherPatterns[i][3];
        DitherTextureList[i].Unlock(0);
    }
    CDiskFileWin32 file;
    CWideString path = EngineCachePath + L"StippleAlphaTexture.dat";
    if (CAFile::PathExists(path)) {
        file.Open(path, FILE_ACCESS_READ, 2);
        CFileDataInputStream in(file, 0x4000);
        if (in.ReadSLONG() == 8) {
            in.Read(stipple.GetAsCArray(), 0x1000);
            StipleFadeTexture.GetSurfaceLevel(0).CopyFromMemoryAutoSwizzle(stipple.GetAsCArray(), 0x80);
            HWInverseStipplePatterns.resize(0x2000, 0);
            in.Read(HWInverseStipplePatterns.GetAsCArray(), 0x8000);
            return;
        }
        file.Close();
    }
    if (!rebuild) {
        CAFile::DoErrorCallback();
        return;
    }
    file.Open(path, FILE_ACCESS_CREATE, 2);
    CFileDataOutputStream out(file);
    out.WriteSLONG(8);
    CArray<unsigned char> pattern;
    BuildAlphaStippleTexture(32, pattern);
    for (long i = 0; i < 0x400; ++i) {
        stipple[i * 4 + 0] = pattern[i];
        stipple[i * 4 + 1] = pattern[i];
        stipple[i * 4 + 2] = pattern[i];
        stipple[i * 4 + 3] = pattern[i];
    }
    out.Write(stipple.GetAsCArray(), 0x1000);
    StipleFadeTexture.GetSurfaceLevel(0).CopyFromMemoryAutoSwizzle(stipple.GetAsCArray(), 0x80);
    BuildHWStipplePatterns(pattern);
    out.Write(((const CArray<unsigned long>&)HWInverseStipplePatterns).GetAsCArray(), 0x8000);
    file.Close();
}
