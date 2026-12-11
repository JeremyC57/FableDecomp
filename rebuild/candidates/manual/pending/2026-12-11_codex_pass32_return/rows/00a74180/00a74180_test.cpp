#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00a74180.cpp"
#endif
bool __fastcall GFAssertFailed(const char*,const char*,const char*,unsigned long){return false;}
typedef unsigned char U8;
struct Block { void* first; void* last; void* limit; };
struct PointValue {float x,y,z;};
struct Triangle {unsigned short index[3];};
struct Entry {const char* key;PointValue position;long bone;};
struct Segment {float x,y,x2,y2;};
static unsigned checks, errors, numbers, concatenations, drops, intersections, shrinks, trial;
static U8 mesh[192];static PointValue points[12];static Triangle tris[4];static Entry entries[4];static Block lines[4];
static char tags[6][24],nums[6][8];static bool accept[4];static int expected_face[4];static int calls[4];
static void check_line(bool v,unsigned line){++checks;if(!v){if(errors<8)printf("trial %u line %u\n",trial,line);++errors;}}
#define ck(v) check_line((v),__LINE__)
static void block(void* p,void* s,void* e,void* c){Block* b=(Block*)p;b->first=s;b->last=e;b->limit=c;}
#ifdef FABLE_TEST_LINK_NAV_CALLER
static unsigned int outer_levels, outer_resizes, outer_clears;
extern "C" long __fastcall num_levels(void* self,void*) {ck(self==mesh);return outer_levels;}
extern "C" void __fastcall resize_lines(Block* vector,void*,unsigned n,const Block* initial){
  ck(vector==(Block*)(mesh+0x48)&&n==outer_levels&&initial->first==0&&initial->last==0&&initial->limit==0);++outer_resizes;
}
extern "C" void* __fastcall empty_line(Block* vector,void*,void* a,void* b){
  ck(vector==lines+outer_clears&&a==vector->first&&b==vector->last);++outer_clears;vector->last=a;return a;
}
#pragma comment(linker,"/alternatename:@run_nav@8=?CalculateNavigationLineInfo@CPhysicsMesh@@AAEXXZ")
#pragma comment(linker,"/alternatename:?CalculateNumberOfNavigationLineLevels@CPhysicsMesh@@ABEJXZ=@num_levels@8")
#pragma comment(linker,"/alternatename:?resize@CLineArrayVector@@QAEXKABUCLineArray@@@Z=@resize_lines@16")
#pragma comment(linker,"/alternatename:?erase@CLineArray@@QAEPAVC2DLineF@@PAV2@0@Z=@empty_line@16")
#endif
extern "C" void __fastcall run_nav(void*,void*);
extern "C" void* __fastcall int_str(void* result,long n){ck(n>0&&n<6);*(const char**)result=nums[n];++numbers;return result;}
extern "C" void* __fastcall join_str(void* result,const char* prefix,const char** num){ck(strcmp(prefix,"NAV_LAYER_0")==0);int n=atoi(*num);ck(n>0&&n<6);*(const char**)result=tags[n];++concatenations;return result;}
extern "C" void __fastcall drop_str(void*,void*){++drops;}
extern "C" bool __fastcall lesser(const char** self,void*,const char** rhs){return strcmp(*self,*rhs)<0;}
extern "C" bool __fastcall plane_hit(void* plane,void*,const PointValue* a,const PointValue* b,const PointValue* c,PointValue* u,PointValue* v){
 int face=int(a-points)/3;ck(a==points+face*3&&b==a+1&&c==a+2);ck(((float*)plane)[2]==1.0f);
 ++intersections;++calls[face];if(!accept[face])return false;
 u->x=float(face);u->y=trial+2.5f;u->z=0;v->x=face+0.5f;v->y=trial-3.5f;v->z=0;return true;
}
extern "C" void __fastcall shrink_array(void* array,void*){ck((Block*)array>=lines&&(Block*)array<lines+4);++shrinks;}
int main(){
 for(unsigned j=0;j<6;++j){sprintf(tags[j],"NAV_LAYER_0%u",j);sprintf(nums[j],"%u",j);}
 for(trial=0;trial<2048;++trial){
   unsigned levels=trial%5,faces=(trial/5)%5,nkeys=0;bool marked[4]={0,0,0,0};unsigned expected_hits=0,expected_shrinks=0;
#ifdef FABLE_TEST_LINK_NAV_CALLER
   levels=1+trial%4;outer_levels=levels;outer_resizes=outer_clears=0;
#endif
   memset(mesh,0,sizeof(mesh));memset(lines,0,sizeof(lines));numbers=concatenations=drops=intersections=shrinks=0;
   for(unsigned f=0;f<4;++f){accept[f]=((trial>>(f+2))&1)!=0;calls[f]=0;for(unsigned j=0;j<3;++j){tris[f].index[j]=(unsigned short)(3*f+j);points[3*f+j].x=(float)j;points[3*f+j].y=(float)(j*j);points[3*f+j].z=10.0f*f+(j==0?-1.0f:j==1?-0.5f:1.5f);}}
   for(unsigned i=0;i<4;++i){
     expected_face[i]=-1;if(((trial>>(i+1))&1)==0)continue;
     unsigned face=faces?((i+(trial/25)%4)%faces):0;
     entries[nkeys].key=tags[i+1];entries[nkeys].position.z=10.0f*face;entries[nkeys].bone=(long)(i-trial);++nkeys;
     if(i<levels){++expected_shrinks;if(faces){++expected_hits;expected_face[i]=face;if(accept[face])marked[face]=true;}}
   }
   block(mesh+0x10,entries,entries+nkeys,entries+4);block(mesh+0x30,tris,tris+faces,tris+4);block(mesh+0x3c,points,points+3*faces,points+12);block(mesh+0x48,lines,lines+levels,lines+4);
   run_nav(mesh,0);
#ifdef FABLE_TEST_LINK_NAV_CALLER
   ck(outer_resizes==1&&outer_clears==levels&&mesh[12]==1);
#endif
   ck(numbers==levels&&concatenations==levels&&drops==2*levels);ck(shrinks==expected_shrinks&&intersections==expected_hits);
   unsigned retained=0;for(unsigned f=0;f<faces;++f)if(!marked[f]){for(unsigned j=0;j<3;++j)ck(tris[retained].index[j]==f*3+j);++retained;}
   ck(((Block*)(mesh+0x30))->first==tris&&((Block*)(mesh+0x30))->last==tris+retained);
   for(unsigned k=0;k<levels;++k){Segment* first=(Segment*)lines[k].first,*last=(Segment*)lines[k].last;bool present=expected_face[k]>=0&&accept[expected_face[k]];
      ck(present?(last==first+1):(last==first));if(present&&last!=first)ck(first->x==float(expected_face[k])&&first->y==trial+2.5f&&first->x2==expected_face[k]+0.5f&&first->y2==trial-3.5f);free(first);}
 }
 printf("00a74180_TEST %s: 2048 cases, %u checks, %u errors\n",errors?"FAIL":"PASS",checks,errors);return errors!=0;
}
#ifndef FABLE_TEST_LINK_NAV_CALLER
#pragma comment(linker,"/alternatename:@run_nav@8=?CalculateLayeredNavigationLineInfo@CPhysicsMesh@@AAEXXZ")
#endif
#pragma comment(linker,"/alternatename:?GFIntToCharString@@YI?AVCCharString@@J@Z=@int_str@8")
#pragma comment(linker,"/alternatename:??H@YI?AVCCharString@@PBDABV0@@Z=@join_str@12")
#pragma comment(linker,"/alternatename:??1CCharString@@QAE@XZ=@drop_str@8")
#pragma comment(linker,"/alternatename:?FastCompare@CCharString@@QBE_NABV1@@Z=@lesser@12")
#pragma comment(linker,"/alternatename:?GetIntersectionWithTriangle@CPlane@@QBE_NABVC3DVector@@00AAV2@1@Z=@plane_hit@28")
#pragma comment(linker,"/alternatename:?DeallocateUnusedMemory@?$CArray@VC2DLineF@@@@QAEXXZ=@shrink_array@8")
