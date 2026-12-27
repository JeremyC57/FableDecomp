// Behaviour test for 0x00B6C980 CLandscapePatchTesselator::GetSizeOfVertex(), linked with the row object.
#include <cstdio>

class CLandscapePatchTesselator {
    virtual long GetSizeOfVertex();
public:
    CLandscapePatchTesselator();   // never called: the object is raw memory, so no class table is needed
    long Call() { return CLandscapePatchTesselator::GetSizeOfVertex(); }
};

int main()
{
    unsigned char raw[0x20] = { 0 };
    if (((CLandscapePatchTesselator*)raw)->Call() == 24) { std::printf("AUTO_TINY_00b6c980_TEST PASS\n"); return 0; }
    std::printf("AUTO_TINY_00b6c980_TEST FAIL\n");
    return 1;
}
