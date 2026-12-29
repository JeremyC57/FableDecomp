// 00ca2280 fit_line
// Leaf: @fit_line@16
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA2280, 500 bytes, `ret 10h`; libvorbis 1.0.1 lib/floor1.c `static void fit_line(...)`, called by floor1_fit 0x00CA26C0.
// Original libvorbis floor1.c; BSD-style terms in reference COPYING.
#ifndef _MSC_VER
#define __stdcall
#define __cdecl
#define __declspec(x)
#endif
extern "C" __declspec(dllimport) double __cdecl floor(double);
#define rint(x) (floor((x)+0.5f))
typedef struct lsfit_acc{
  long x0;
  long x1;

  long xa;
  long ya;
  long x2a;
  long y2a;
  long xya; 
  long an;
} lsfit_acc;
extern "C" {
static void fit_line(lsfit_acc *a,int fits,int *y0,int *y1){
  long x=0,y=0,x2=0,y2=0,xy=0,an=0,i;
  long x0=a[0].x0;
  long x1=a[fits-1].x1;

  for(i=0;i<fits;i++){
    x+=a[i].xa;
    y+=a[i].ya;
    x2+=a[i].x2a;
    y2+=a[i].y2a;
    xy+=a[i].xya;
    an+=a[i].an;
  }

  if(*y0>=0){
    x+=   x0;
    y+=  *y0;
    x2+=  x0 *  x0;
    y2+= *y0 * *y0;
    xy+= *y0 *  x0;
    an++;
  }

  if(*y1>=0){
    x+=   x1;
    y+=  *y1;
    x2+=  x1 *  x1;
    y2+= *y1 * *y1;
    xy+= *y1 *  x1;
    an++;
  }
  
  if(an){
    /* need 64 bit multiplies, which C doesn't give portably as int */
    double fx=x;
    double fy=y;
    double fx2=x2;
    double fxy=xy;
    double denom=1./(an*fx2-fx*fx);
    double a=(fy*fx2-fxy*fx)*denom;
    double b=(an*fxy-fx*fy)*denom;
    *y0=rint(a+b*x0);
    *y1=rint(a+b*x1);
    
    /* limit to our range! */
    if(*y0>1023)*y0=1023;
    if(*y1>1023)*y1=1023;
    if(*y0<0)*y0=0;
    if(*y1<0)*y1=0;
    
  }else{
    *y0=0;
    *y1=0;
  }
}

/* Same-TU caller (the fit_line calls of floor1.c floor1_fit), present so that the static is emitted. Not graded. */
void __cdecl fit_line_caller(lsfit_acc *a,int fits,int *y0,int *y1){ fit_line(a,fits,y0,y1); }
}
