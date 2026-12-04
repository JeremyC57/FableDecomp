#include "../tests/00/6b/CRegionBinaryFixture.h"
struct TestRegion : CRegion {
    const CCharString& definitionName() const { return RegionDefName; }
    bool matches(unsigned int n, unsigned int m, unsigned int mask) const
    {
        if (Maps.size()!=n || VisMaps.size()!=m) return false;
        for (unsigned int i=0;i<n;++i) if (Maps[i]!=(long)(i*3+8)) return false;
        for (unsigned int i=0;i<m;++i) if (VisMaps[i]!=-(long)i-3) return false;
        return !strcmp(lookup(&Name,false).text,"Oakvale") && !strcmp(lookup(&DisplayName,false).text,"Oak Vale")
            && !strcmp(lookup(&RegionDefName,false).text,mask&1?"REGION_DEF":"Other")
            && !strcmp(lookup(&MiniMapGraphic,false).text,"oak.dds") && AppearOnWorldMap==((mask&1)!=0)
            && CreatureGenerationEnabled==((mask&2)!=0) && SoundThemesEnabled==((mask&4)!=0)
            && MiniMapScale==2.75f && MiniMapOffset.X==-19 && MiniMapOffset.Y==320
            && WorldMapOffset.X==12 && WorldMapOffset.Y==-1;
    }
};
static void append(const void* src,unsigned int n) { if(streamLength+n>sizeof(serialized))abort();memcpy(serialized+streamLength,src,n);streamLength+=n; }
static void integer(long n){ append(&n,4); }
static void scalar(float n){append(&n,4);}
static void textField(const char* text){unsigned int n=strlen(text);append(&n,4);append(text,n);}
int main()
{
    const char* names[] = {"", "REGION_DEF", "Other", "REGION_DEF"};
    TestRegion region;
    for (unsigned int i = 0; i < 16; ++i) {
        const char* next = names[(i + i/4) % 4];
        CCharString name(next, -1);
        definitions = 0;
        region.SetRegionDefName(name);
        if (strcmp(lookup(&region.definitionName(),false).text, next)) return 1;
        if (definitions != (unsigned int)(strcmp(next,"REGION_DEF") == 0)) return 2;
        definitions = 0;
        region.SetRegionDefName(region.definitionName());
        if (strcmp(lookup(&region.definitionName(),false).text, next)) return 3;
        if (definitions != (unsigned int)(strcmp(next,"REGION_DEF") == 0)) return 4;
    }
    puts("CRegion_006bc1d0_TEST PASS 32 updates including alias and repeating names");
    return 0;
}
