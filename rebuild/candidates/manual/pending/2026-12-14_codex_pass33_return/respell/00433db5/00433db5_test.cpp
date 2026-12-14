#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include <stdio.h>
#include <assert.h>

namespace std {
template<> vector<CWideString>& vector<CWideString>::operator=(const vector<CWideString>&);
}
static int live, copies, assigns, drops, nextMarker;
static long labels[64];
CWideString::CWideString() : PStringData(reinterpret_cast<CWideStringData*>(&labels[nextMarker++])) {++live;}
CWideString::CWideString(const CWideString& other) : PStringData(other.PStringData) {++live;++copies;}
CWideString::~CWideString() {--live;++drops;}
const CWideString& CWideString::operator=(const CWideString& other) {PStringData=other.PStringData;++assigns;return *this;}
long CWideString::GetLength() const {return reinterpret_cast<long*>(PStringData)-labels;}

typedef std::vector<CWideString> Strings;
struct Range : Strings {
    Range(unsigned int count,unsigned int space) {
        _M_start=_M_finish=_M_end_of_storage.allocate(space);
        _M_end_of_storage._M_data=_M_start+space;
        for (unsigned i=0;i<count;++i) {new (_M_finish) CWideString();++_M_finish;}
    }
    CWideString* allocated(const Strings& from) {
        return _M_allocate_and_copy(from.size(),from.begin(),from.end());
    }
};
static void verify(const CWideString* p,unsigned n) {
    for (unsigned i=0;i<n;++i) assert(p[i].GetLength()==long(i));
}
static void release(CWideString* p,unsigned n) {
    for (unsigned i=0;i<n;++i) p[i].~CWideString();
    free(p);
}
static void exercise(unsigned seed) {
    const unsigned n=seed%17,old=(seed/17)%13,room=old+(seed/221)%9;
    nextMarker=0;
    Range from(n,n),to(old,room);
    const Strings& input=from;
    CWideString* raw=static_cast<CWideString*>(malloc(sizeof(CWideString)*(n+1)));
    CWideString* end=std::__uninitialized_copy(input.begin(),input.end(),raw,std::__false_type());
    assert(end==raw+n && live==int(old+2*n));verify(raw,n);release(raw,n);
    CWideString* other=to.allocated(input);
    assert((other!=0)==(n!=0) && live==int(old+2*n));verify(other,n);release(other,n);
    Strings& target=to;
    copies=assigns=drops=0;
    assert(&(target=target)==&target && !copies && !assigns && !drops);
    assert(&(target=from)==&target && target.size()==n && live==int(2*n));
    const int overwritten=n>room?0:int(n<old?n:old);
    assert(assigns==overwritten && copies==int(n)-overwritten && drops==int(old)-overwritten);
    verify(target.begin(),n);verify(input.begin(),n);
}
int main() {
    for (unsigned seed=0;seed!=8192;++seed) {exercise(seed);assert(live==0);}
    puts("00433d8a_TEST PASS 8192 const raw range copies, checked end pointer and lifetime");
    puts("00433db5_TEST PASS 8192 typed allocations and range copies including empty");
    puts("00433df0_TEST PASS 8192 self, replace, grow within capacity and shrink assignments");
    return 0;
}
