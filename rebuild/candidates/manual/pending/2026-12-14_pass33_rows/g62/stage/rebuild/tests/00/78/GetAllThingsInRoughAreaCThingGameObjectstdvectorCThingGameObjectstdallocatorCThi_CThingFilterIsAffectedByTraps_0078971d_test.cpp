#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "0078971d.cpp"
// The row keeps vector<CThingGameObject*>::_M_insert_overflow declaration-only (its owner is the landed 0x00788FFC row);
// the test supplies the STLport growth body so push_back links.
namespace std {
template<class _Tp,class _Alloc> void vector<_Tp,_Alloc>::_M_insert_overflow(iterator position,const _Tp& x,const __true_type&,size_type fillLength,bool atEnd) {
    const size_type oldSize=size();const size_type len=oldSize+(max)(oldSize,fillLength);
    _Tp* newStart=this->_M_end_of_storage.allocate(len);
    _Tp* newFinish=(_Tp*)__copy_trivial(this->_M_start,position,newStart);
    newFinish=fill_n(newFinish,fillLength,x);
    if(!atEnd) newFinish=(_Tp*)__copy_trivial(position,this->_M_finish,newFinish);
    _M_clear();_M_set(newStart,newFinish,newStart+len);
}
}


template<class T> union Storage {unsigned long align;unsigned char bytes[sizeof(T)];T* get(){return reinterpret_cast<T*>(bytes);}};
template<class T> struct Range {T* first;T* last;T* limit;};
template<class T> static Range<T>& range(void* p){return *reinterpret_cast<Range<T>*>(p);}
static Storage<CThingSearchTools> search;
static Storage<NThingMap::CThingMap> map;
static Storage<CTCMapwho> components[6];
static Storage<CThingGameObject> actors[6];
static NThingMap::CMapwhoNode nodes[12];
static NThingMap::CMapwhoLevelInfo info;
static NThingMap::CThingMapCell cell;
static Range<NThingMap::CThingMapCell> row;
static unsigned rejected,lookups,clips;
unsigned long CThingSearchTools::NoLookups,CThingSearchTools::SearchID,CThingSearchTools::NoThingsScanned;
namespace NThingMap {long MaxLayers=1;extern const CLayerInfo LayerInfo[1]={};}
inline bool __fastcall NCreatureMode::IsAbleToBeAttacked(const CThing& thing){return &thing!=actors[rejected].get();}
inline bool CThingFilter_HasTC::operator()(const CThing& thing) const {return thing.HasTC(Type);}
inline bool CThingFilter_IsNotList::operator()(const CThing& thing) const {
    for(unsigned i=0;i<PNotList->size();++i)if((*PNotList)[i]==&thing)return false;
    return true;
}
inline CTCCreatureModeManager::CModeBase& CTCCreatureModeManager::GetCurrentMode()const {std::abort();}
inline void CThingSearchTools::GetAllThingMapsInArea(const C2DBoxI&,std::vector<NThingMap::CThingMap*>& maps)const{
    if(this!=search.get())std::abort();++lookups;
    static NThingMap::CThingMap* entry=map.get();Range<NThingMap::CThingMap*>& p=range<NThingMap::CThingMap*>(&maps);
    if(p.first!=p.last)std::abort();p.first=&entry;p.last=p.limit=&entry+1;
}
inline C2DBoxI CThingSearchTools::ClipAndConvertWorldMapAreaToLocalArea(const NThingMap::CThingMap& input,const C2DBoxI& box)const{
    if(&input!=map.get())std::abort();++clips;return box;
}
int main(){
    info.Extents.X=info.Extents.Y=1;
    Range<NThingMap::CMapwhoLevelInfo>& infos=range<NThingMap::CMapwhoLevelInfo>(map.bytes+4);
    infos.first=&info;infos.last=infos.limit=&info+1;
    Range<Range<NThingMap::CThingMapCell> >& rows=range<Range<NThingMap::CThingMapCell> >(map.bytes+0x14);
    rows.first=&row;rows.last=rows.limit=&row+1;row.first=&cell;row.last=row.limit=&cell+1;
    unsigned cases=0;
    for(unsigned mask=0;mask<64;++mask)for(rejected=0;rejected<6;++rejected)for(unsigned flags=0;flags<16;++flags){
        std::vector<const CThing*> excluded;
        if(flags&2)excluded.push_back(actors[0].get());
        for(unsigned i=0;i<6;++i){
            *reinterpret_cast<unsigned long*>(actors[i].bytes+0x6c)=(mask&(1<<i))?7:3;
            *reinterpret_cast<unsigned long*>(actors[i].bytes+0x20+(TCI_SHOT_DEFINITION/32)*4)=(i==1 && flags&4)?1ul<<(TCI_SHOT_DEFINITION%32):0;
            *reinterpret_cast<CThing**>(components[i].bytes+4)=actors[i].get();
            nodes[2*i].PMapwho=nodes[2*i+1].PMapwho=components[i].get();
            nodes[2*i].PNext=(flags&8)?nodes+2*i+1:(i==5?0:nodes+2*i+2);
            nodes[2*i+1].PNext=i==5?0:nodes+2*i+2;
        }
        cell.PFirstNode=nodes;
        C2DBoxI query;query.TLX=query.TLY=0;query.BRX=(flags&1)?1:0;query.BRY=1;
        TrapResult found;
        search.get()->GetAllThingsInRoughArea<CThingGameObject>(query,GFFilter_Bind4(
            CThingFilter_IsNotList(excluded),CThingFilter_IsAbleToBeAttacked(),
            std::not1(CThingFilter_HasTC(TCI_SHOT_DEFINITION)),CThingFilter_IsAffectedByTraps()),found);
        unsigned expected=0;
        if(flags&1)for(unsigned i=0;i<6;++i)
            if(mask&(1<<i))if(i!=rejected && !(i==0 && flags&2) && !(i==1 && flags&4)){
                if(expected>=found.size() || found[expected++]!=actors[i].get())return 1;
            }
        if(found.size()!=expected)return 2;++cases;
    }
    if(cases!=6144 || lookups!=cases || clips!=cases || CThingSearchTools::NoLookups!=cases)return 3;
    std::printf("0078971d_TEST PASS %u filtered, empty, and duplicate-node searches\n",cases);return 0;
}
