// NFractal::CHeteroTerrainFractal::GetFractalHeight -- evaluate the octave-weighted terrain height.
// Flags:
// Retail: 00f36a30,361 bytes, const thiscall with a point reference.
// Leaf: ?GetFractalHeight@CHeteroTerrainFractal@NFractal@@UBENABVC2DVector@@@Z
#define FABLE_RETAIL_C2DVECTOR
#include "rebuild_abi.h"
#include "engine/NFractal.h"
#include <math.h>
#ifdef _MSC_VER
#pragma intrinsic(cos)
#endif
template<class T,class L,class U> inline void FABLE_FASTCALL GFLimit(T& value,const L& lower,const U& upper){if(value<lower)value=lower;else if(value>upper)value=upper;}
inline double FABLE_FASTCALL GFCos(float angle){return cos(angle*(double)6.2831855f);}

inline float NFractal::CNoise::SCurve(float t)const{return t*t*(3.0-2.0*t);}
inline float NFractal::CNoise::Lerp(float t,float a,float b)const{return a+t*(b-a);}
inline float NFractal::CNoise::At2(const C2DVector& point,float rx,float ry)const{return rx*point.X+ry*point.Y;}


double NFractal::CHeteroTerrainFractal::GetFractalHeight(const C2DVector& map_point)const
{
 C2DVector point=map_point;
 const NFractal::CNoise& noise=Noise;
 double offset=0.0;
 double value=offset+noise.PerlinNoise(point);
 point.X*=Lacunarity;point.Y*=Lacunarity;
 long i;
 for(i=1;i<Octaves;++i){
  double increment=noise.PerlinNoise(point)+offset;
  increment*=ExponentArray[i];increment*=value;
  value+=increment;
  point.X*=Lacunarity;point.Y*=Lacunarity;
 }
 double remainder=Octaves-(long)Octaves;
 if(remainder!=0.0){
  double increment=(noise.PerlinNoise(point)+offset)*ExponentArray[i];
  value+=remainder*increment*value;
 }
 value+=0.48;value/=1.5;
 GFLimit(value,0.0,1.0);
 return value;
}