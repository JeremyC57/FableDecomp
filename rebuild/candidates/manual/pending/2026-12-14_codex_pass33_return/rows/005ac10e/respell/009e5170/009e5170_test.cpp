#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <cstring>
struct StringBlock {char* data;unsigned long length;unsigned long reserved;};
class CCharString {
protected:static const char NullChar;
public:StringBlock* string;bool FastCompare(const CCharString&) const;
};
const char CCharString::NullChar=0;
class CSymbolMap;
template<class V>class CCompareString {};
namespace std {template<class K,class V>struct pair {K first;V second;};}
template<class K,class V,class Compare>class CVectorMap {
public:
    typedef std::pair<K,V> Pair;
    Pair* first;Pair* last;Pair* end;unsigned flags;
    const Pair* LowerBound(const K&) const;
};
class CSymbolMap {
    unsigned virtualTable;
public:
    class CSymbolInfo { public:CCharString group,name;long Val; };
    typedef CVectorMap<CCharString,CSymbolInfo,CCompareString<CSymbolInfo> > Index;
    Index index;
    bool FindSymbol(const CCharString&,long&) const;
};
// Keys use zero-padded storage. The retail order first considers length, then the unsigned 32-bit words.
static bool less(const CCharString& a,const CCharString& b) {
    if(a.string==b.string)return false;
    if(!a.string)return true;
    if(!b.string)return false;
    if(a.string->length!=b.string->length)return a.string->length<b.string->length;
    for(unsigned end=0;end<a.string->length;end+=4)
        for(int k=3;k>=0;--k) {
            unsigned char left=a.string->data[end+k],right=b.string->data[end+k];
            if(left!=right)return left<right;
        }
    return false;
}
inline bool CCharString::FastCompare(const CCharString& other) const {return less(*this,other);}
static bool (CCharString::* const fixtureReference)(const CCharString&)const=&CCharString::FastCompare;
int main() {
    char storage[14][16]={"","a","z","aa","az","za","zz","test","sett","test0","test1","test0000","test0001",""};
    StringBlock blocks[14];CCharString keys[15];
    for(unsigned k=0;k<14;++k){blocks[k].data=storage[k];blocks[k].length=strlen(storage[k]);keys[k].string=blocks+k;}
    keys[14].string=0;
    for(unsigned state=0;state<8192;++state) {
        unsigned chosen=(state*7+(state>>4))%15;
        CSymbolMap symbols;CSymbolMap::Index::Pair entries[13];unsigned count=0;
        for(unsigned i=0;i<13;++i)if((state>>i)&1) {
            unsigned position=count++;
            while(position && less(keys[i],entries[position-1].first)){entries[position]=entries[position-1];--position;}
            entries[position].first=keys[i];entries[position].second.Val=37*i+8;
        }
        symbols.index.first=entries;symbols.index.end=symbols.index.last=entries+count;
        unsigned expected=0;while(expected<count && less(entries[expected].first,keys[chosen]))++expected;
        bool exists=expected<count && !less(keys[chosen],entries[expected].first);
        assert(fixtureReference);long value=-1;assert(symbols.FindSymbol(keys[chosen],value)==exists);assert(value==(exists?entries[expected].second.Val:-1));
    }
    puts("009e5170_TEST PASS 8192 signed symbol values and misses");
}
