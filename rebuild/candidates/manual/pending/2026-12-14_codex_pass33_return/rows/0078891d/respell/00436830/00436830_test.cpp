#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
namespace NThingMap {
class CThingMapCell {public:void* first;};
class CThingMap {public:const CThingMapCell& PeekCell(unsigned char,unsigned long,unsigned long) const;};
}
struct Level {long size,x,y,shift,things;};
template<class T> struct Range {T* first;T* last;T* limit;};
int main(){
    union {long alignment;char bytes[52];} map={0};
    NThingMap::CThingMapCell data[3][143];Range<NThingMap::CThingMapCell> cellRows[3];Level levels[3];
    Range<Level>& levelArray=*reinterpret_cast<Range<Level>*>(map.bytes+4);
    levelArray.first=levels;levelArray.last=levelArray.limit=levels+3;
    Range<Range<NThingMap::CThingMapCell> >& cellArray=*reinterpret_cast<Range<Range<NThingMap::CThingMapCell> >*>(map.bytes+20);
    cellArray.first=cellRows;cellArray.last=cellArray.limit=cellRows+3;
    unsigned calls=0;
    for(unsigned width=1;width<=13;++width){
        for(unsigned layer=0;layer<3;++layer){
            levels[layer].x=width;levels[layer].y=11;cellRows[layer].first=data[layer];cellRows[layer].last=cellRows[layer].limit=data[layer]+width*11;
        }
        for(unsigned layer=0;layer<3;++layer)for(unsigned x=0;x<width;++x)for(unsigned y=0;y<11;++y){
            const NThingMap::CThingMap& thingMap=*reinterpret_cast<NThingMap::CThingMap*>(map.bytes);
            if(&thingMap.PeekCell(static_cast<unsigned char>(layer),x,y)!=data[layer]+y*width+x)return 1;++calls;
        }
    }
    std::printf("00436830_TEST PASS %u layer and grid lookups\n",calls);return 0;
}
