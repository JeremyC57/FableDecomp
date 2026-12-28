// CEngineResourceManager::BuildAlphaStippleTexture(long,CArray<unsigned char>&) -- generates wrapped-density-ordered alpha dither texture
// Flags: /Gr
// Leaf: ?BuildAlphaStippleTexture@CEngineResourceManager@@AAEXJAAV?$CArray@E@@@Z
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#include "engine/CEngineResourceManager.h"
#include "engine/C2DVector.h"
// GFRandom: Ego_r 0x004183C0 / FableWin ?GFRandom@@YIKKPAK@Z, inline here (retail 0x00B3BE92 expands the recurrence; an
// out-of-line copy is 0x004CDAE0); GFROR13 ?GFROR13@@YIJK@Z 0x00497890 stays a call. Same local definition as the landed rows.
long __fastcall GFROR13(unsigned long);
inline unsigned long __fastcall GFRandom(unsigned long range,unsigned long* seed) { *seed=(unsigned long)GFROR13(*seed*0x24a1+0x24df); return range?*seed%range:0; }
#include <stdlib.h>
#include "stlport/fable_vector_byte_size.h"   // the copies of vector<unsigned char>::resize 0x00486189 and of its callees are their size-built homes
// The size-built vector<bool>(n, value, a) 0x00451583 and its base constructor 0x00450CCC, STLport's texts (CArray<bool>(n, value) uses them).
// Inline-budget: FABLE_FORCEINLINE -- the size-built constructor expands the fill loop (0x0045159A..0x004515A8); with inline it calls fill_n.
namespace std {
template<> FABLE_FORCEINLINE bool* fill_n(bool* first, unsigned int n, const bool& x) { for (; n > 0; --n, ++first) *first = x; return first; }

#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template<> inline _Vector_base<bool, allocator<bool> >::_Vector_base(size_t n, const allocator<bool>& a) : _M_start(0), _M_finish(0), _M_end_of_storage(a, 0)
{
    _M_start = _M_end_of_storage.allocate(n);
    _M_finish = _M_start;
    _M_end_of_storage._M_data = _M_start + n;
}
#ifdef _MSC_VER
#pragma optimize("y", off)
#endif
template<> inline vector<bool>::vector(size_type n, const bool& value, const allocator<bool>& a) : _Vector_base<bool, allocator<bool> >(n, a)
{
    this->_M_finish = std::fill_n(this->_M_start, n, value);
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
}
namespace std { template<class _Tp> inline void swap(_Tp& a,_Tp& b) { _Tp tmp=a; a=b; b=tmp; } }   // STLport 4.6 _algobase.h (no shared copy yet)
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