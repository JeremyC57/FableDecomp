#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
class CEngineLandscapeMap {};
class CEngineLandscapePatch {
public:
    void* dispatch;
    CEngineLandscapeMap* Map;
    char storage[48];
    unsigned short MapX, MapY;
    char trailer[12];
    void Initialise(CEngineLandscapeMap*, long, long);
};
int main()
{
    CEngineLandscapeMap maps[4];
    unsigned long seed = 17;
    for(int i=0;i<65536;++i) {
        CEngineLandscapePatch p, expected;
        memset(&p,i,sizeof p);
        expected=p;
        seed=1664525*seed+1013904223;
        const long x=(long)seed;
        const long y=(long)~(seed>>2);
        expected.Map=i%5==4?0:&maps[i%5];
        expected.MapX=(unsigned short)x;
        expected.MapY=(unsigned short)y;
        p.Initialise(expected.Map,x,y);
        if(memcmp(&p,&expected,sizeof p)) return 1;
    }
    puts("00bf3700_TEST PASS 65536 complete records");
    return 0;
}
