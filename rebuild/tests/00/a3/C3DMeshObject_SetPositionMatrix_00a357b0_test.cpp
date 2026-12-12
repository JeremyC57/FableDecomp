// C32X test port (repo contract): linked mode (FABLE_TEST_LINK_SUBJECT), so the test links the row object instead of including
// the row text by Codex's file name "00a357b0.cpp". Codex linked a separate probe object (probe.cpp) whose ProbeRight called the
// out-of-line CRightHandedSet::GetRight 0x0049CE00 (landed: Forward x Up). The repo test links only the row object, so ProbeRight
// is defined here over the header's inline GetRight (the same Forward x Up arithmetic). Codex's cases otherwise unchanged.
#define FABLE_TEST_LINK_SUBJECT
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_C3DMESHOBJECT_SETPOSITIONMATRIX_PASS32
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_C3DVECTOR
#include "engine/CRightHandedSet.h"
#include "engine/C3DMeshObject.h"
#else
#include "00a357b0.cpp"
#endif
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
class BasisFixture : public CRightHandedSet {
public:
    void set(const C3DVector& up,const C3DVector& forward) { Up=up; Forward=forward; }
};
static C3DVector ProbeRight(const CRightHandedSet& axes) { return axes.GetRight(); }   // test model of 0x0049CE00
static void require(bool ok) { if(!ok) abort(); }
static bool closeEnough(float a,double b) { return fabs(a-b)<=0.000002*(1+fabs(b)); }
int main() {
    unsigned aliasedPosition=0,aliasedAxes=0,zero=0;
    for (unsigned i=0;i<8192;++i) {
        unsigned storage[sizeof(C3DMeshObject)/4];
        for (unsigned k=0;k<sizeof(storage)/4;++k) storage[k]=0x40500000u+k;
        C3DMeshObject* mesh=reinterpret_cast<C3DMeshObject*>(storage);
        float* matrix=reinterpret_cast<float*>(storage+4);
        C3DVector p(int(i%33)-16,(int(i%55)-27)*.25f,(i%43)*.5f);
        C3DVector u((int(i%13)-6)*.5f,int(i%9)-4,(int(i%11)-5)*.125f);
        C3DVector f(int(i%5)-2,(int(i%17)-8)*.25f,int(i%19)-9);
        float scale=(int(i%9)-4)*.5f;
        if(i%23==0) f=u;
        if(scale==0) ++zero;
        BasisFixture basis;
        basis.set(u,f);
        C3DVector right=ProbeRight(basis);
        require(closeEnough(right.X,f.Y*u.Z-f.Z*u.Y) && closeEnough(right.Y,f.Z*u.X-f.X*u.Z) && closeEnough(right.Z,f.X*u.Y-f.Y*u.X));
        const CRightHandedSet* axes=&basis;
        const C3DVector* input=&p;
        if(i%4==1) {
            // The translation is read after SetIdentity has reset row four.
            input=reinterpret_cast<C3DVector*>(matrix+9);
            p=C3DVector(0,0,0);++aliasedPosition;
        } else if(i%4==2) {
            memcpy(matrix,&basis,sizeof(basis));
            axes=reinterpret_cast<CRightHandedSet*>(matrix);++aliasedAxes;
        } else if(i%4==3) {
            // The input aliases the first three floats of the matrix after SetIdentity.
            input=reinterpret_cast<C3DVector*>(matrix);
            p=C3DVector(1,0,0);++aliasedPosition;
        }
        unsigned prior[sizeof(storage)/4];
        memcpy(prior,storage,sizeof(prior));
        mesh->SetPositionMatrix(*input,*axes,scale);
        require(!memcmp(storage,prior,16) && !memcmp(storage+16,prior+16,sizeof(storage)-64));
        double expect[12]={-(f.Y*u.Z-f.Z*u.Y),-(f.Z*u.X-f.X*u.Z),-(f.X*u.Y-f.Y*u.X),
                           -f.X,-f.Y,-f.Z,u.X,u.Y,u.Z,p.X,p.Y,p.Z};
        for (unsigned j=0;j<12;++j) require(closeEnough(matrix[j],j<9?expect[j]*scale:expect[j]));
    }
    printf("8192 matrices, %u aliased translations, %u aliased orientations, %u zero scales\n",aliasedPosition,aliasedAxes,zero);
    puts("00a357b0_TEST PASS");return 0;
}