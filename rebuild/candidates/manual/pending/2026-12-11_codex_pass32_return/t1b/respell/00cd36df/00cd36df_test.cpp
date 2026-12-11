#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "00cd36df.cpp"

static int copies, clears;
CScriptGameResourceObjectScriptedThingBase::CScriptGameResourceObjectScriptedThingBase() { memset(_data,0,sizeof(_data)); }
CScriptGameResourceObjectScriptedThingBase::CScriptGameResourceObjectScriptedThingBase(
    const CScriptGameResourceObjectScriptedThingBase& rhs)
{
    memcpy(_data,rhs._data,sizeof(_data));
    ++copies;
}
namespace std {
template<class T,class A> void vector<T,A>::_M_clear()
{
    ++clears;
    free(_M_start);
}
}
typedef CScriptGameResourceObjectScriptedThingBase Handle;
class Probe : public std::vector<Handle> {
public:
    void grow(unsigned int n,unsigned int where,unsigned int count) {
        _M_start=reinterpret_cast<Handle*>(malloc((n+1)*sizeof(Handle)));
        _M_finish=_M_start+n;
        _M_end_of_storage=_M_finish;
        for(unsigned int i=0;i<=n;++i) new(_M_start+i) Handle();
        for(unsigned int i=0;i<n;++i) memset(_M_start[i]._data,static_cast<int>(10+i),sizeof(Handle));
        memset(_M_start[n]._data,90,sizeof(Handle));
        _M_insert_overflow(_M_start+where,_M_start[n],std::__false_type(),count,where==n);
    }
};
int main() {
    for(unsigned int n=0;n<=5;++n) for(unsigned int where=0;where<=n;++where)
    for(unsigned int count=1;count<=4;++count) {
        Probe v; copies=clears=0;
        v.grow(n,where,count);
        if(v.size()!=n+count || copies!=int(n+count) || clears!=1 ||
           v._M_end_of_storage-v._M_start!=n+(n>count?n:count)) return 1;
        for(unsigned int i=0;i<n+count;++i) {
            unsigned char want=static_cast<unsigned char>(i<where?10+i:(i<where+count?90:10+i-count));
            for(unsigned int b=0;b<sizeof(Handle);++b) if(v._M_start[i]._data[b]!=want) return 2;
        }
        free(v._M_start);
    }
    puts("00cd36df_TEST PASS");
    return 0;
}
