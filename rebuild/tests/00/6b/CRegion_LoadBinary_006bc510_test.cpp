#include "../tests/00/6b/CRegionBinaryFixture.h"
struct TestRegion : CRegion {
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
    unsigned int count=0;
    for (unsigned int mask=0; mask<8; ++mask) {
        TestRegion region;
        for (unsigned int step=0;step<6;++step) {
            unsigned int n=(5+step*3)%7, m=(step*2+4)%6, xs=step%4;
            streamLength=0; integer(n);integer(m);
            for(unsigned int i=0;i<n;++i)integer(i*3+8);
            for(unsigned int j=0;j<m;++j)integer(-(long)j-3);
            textField("Oakvale");textField("Oak Vale");textField(mask&1?"REGION_DEF":"Other");textField("oak.dds");
            const unsigned char flags[]={ (unsigned char)(mask&1),(unsigned char)(mask&2),(unsigned char)(mask&4) };append(flags,3);
            scalar(2.75f);integer(-19);integer(320);integer(12);integer(-1);integer(xs);
            for(unsigned int j=0;j<xs;++j){textField(j%2?"west":"east");scalar((float)j+2);scalar(4.0f-(float)j);}
            firstChunk=(step%3==0)?0:(step%3==1)?streamLength:streamLength/2;
            definitions=0;exitWrites=0;splits=0;
            CDataInputStream input;region.LoadBinary(input);
            if (!region.matches(n,m,mask)||input.GetPosition()!=streamLength||definitions!=(mask&1)||exitWrites!=xs) return 1;
            if(xs && (exitLocations[0].X!=(xs>2?4.0f:2.0f)||exitLocations[0].Y!=(xs>2?2.0f:4.0f)))return 2;
            if(xs>=2 && (exitLocations[1].X!=3 ||exitLocations[1].Y!=3))return 3;
            ++count;
        }
    }
    printf("006bc510_TEST PASS %u region streams\n",count);
    return 0;
}
