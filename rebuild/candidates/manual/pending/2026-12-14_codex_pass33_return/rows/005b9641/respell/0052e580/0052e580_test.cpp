#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_C2DVECTOR
#include "engine/C2DVector.h"
#include <cassert>
#include <cstdio>
namespace NUISystem {
class CUIScreenUnitConverter {
    static bool IsUsingRelativeCoords;
    static float BackBufferWidth, BackBufferHeight, DefaultBackBufferWidth, DefaultBackBufferHeight;
public:
    static C2DVector __fastcall ConvertVector(C2DVector);
    static void configure(bool relative, float width, float height, float defaultWidth, float defaultHeight) {
        IsUsingRelativeCoords=relative; BackBufferWidth=width; BackBufferHeight=height;
        DefaultBackBufferWidth=defaultWidth; DefaultBackBufferHeight=defaultHeight;
    }
};
bool CUIScreenUnitConverter::IsUsingRelativeCoords;
float CUIScreenUnitConverter::BackBufferWidth,CUIScreenUnitConverter::BackBufferHeight;
float CUIScreenUnitConverter::DefaultBackBufferWidth,CUIScreenUnitConverter::DefaultBackBufferHeight;
}
int main() {
    typedef NUISystem::CUIScreenUnitConverter Converter;
    for (unsigned i=0;i<8192;++i) {
        bool relative=(i&1)!=0;
        float width=float((i/2)%11), height=float((i/22)%17);
        float dx=float(1u<<((i/7)%6)), dy=float(1u<<((i/13)%7));
        Converter::configure(relative,width,height,dx,dy);
        C2DVector input(float(int(i%291)-145),float(int((i*19)%391)-195));
        C2DVector converted=Converter::ConvertVector(input);
        assert(converted.X==(relative?input.X*width/dx:input.X));
        assert(converted.Y==(relative?input.Y*height/dy:input.Y));
    }
    puts("0052e580_TEST PASS 8192 physical screen-vector conversions");
}
