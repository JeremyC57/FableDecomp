#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCONTAINMENTVOLUME
#define FABLE_RETAIL_CONTAINMENT_PLANE_TEST_PASS33
#include "engine/CContainmentVolume.h"
#include "engine/CPlane.h"
#include <assert.h>
#include <stdio.h>
class CIsContainingPoint {
public:
    CIsContainingPoint(const C3DVector& point) : Point(point) { }
    bool operator()(const CPlane& plane) const {
        return Point.Z * plane.Normal.Z + Point.Y * plane.Normal.Y + Point.X * plane.Normal.X - plane.Distance > 0.0f;
    }
private:
    C3DVector Point;
};

int main(){
    unsigned words[4]={0};CPlane planes[4];words[1]=(unsigned)planes;
    const CContainmentVolume* volume=reinterpret_cast<const CContainmentVolume*>(words);
    for(unsigned i=0;i<8192;++i) {
        words[2]=i%5;C3DVector point;point.X=float(int(i%11)-5);point.Y=float(int(i%9)-4);point.Z=float(int(i%7)-3);
        bool expected=true;
        for(unsigned j=0;j<4;++j){
            planes[j].Normal.X=float(int((j+i)%3)-1);
            planes[j].Normal.Y=float(int((2*j+i/3)%3)-1);
            planes[j].Normal.Z=float(int((j+i/5)%3)-1);
            planes[j].Distance=float(int((i+j)%7)-3);
            if(j<words[2]) expected=expected && (point.X*planes[j].Normal.X+point.Y*planes[j].Normal.Y+point.Z*planes[j].Normal.Z>planes[j].Distance);
        }
        assert(volume->IsContainingPoint(point)==expected);
    }
    puts("00a75730_TEST PASS 8192 empty, boundary and multi-plane containment checks with the native point wrapper");
}
