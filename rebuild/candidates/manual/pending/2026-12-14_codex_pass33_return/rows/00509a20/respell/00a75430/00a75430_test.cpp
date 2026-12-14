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
    unsigned words[4]={0};CPlane plane;
    words[1]=(unsigned)&plane;words[2]=1;
    const CContainmentVolume* volume=reinterpret_cast<const CContainmentVolume*>(words);
    for(unsigned i=0;i<8192;++i) {
        unsigned axis=i%3;C3DVector point;point.X=float(int(i%31)-15);point.Y=float(i%43);point.Z=-float(i%79);
        plane.Normal.X=axis==0;plane.Normal.Y=axis==1;plane.Normal.Z=axis==2;
        float coordinate=axis==0?point.X:axis==1?point.Y:point.Z;
        plane.Distance=coordinate+float(int(i%5)-2)*0.25f;
        assert(volume->IsContainingPoint(point)==(coordinate>plane.Distance));
    }
    puts("00a75430_TEST PASS 8192 copied points and signed containment changes across all three axes");
}
