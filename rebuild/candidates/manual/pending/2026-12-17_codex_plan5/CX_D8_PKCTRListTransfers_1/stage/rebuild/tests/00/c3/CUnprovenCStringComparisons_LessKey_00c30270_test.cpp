#include <stdio.h>
#include <string.h>
// CEventCriteriaComparator::LessKey(const void*,const void*) -- Compare two stored strings through original CString comparison.
// Leaf: ?LessKey@CEventCriteriaComparator@@UAEHPBX0@Z
// Descriptive. Slot 3 at 012b4b00 and 012b4bd8 tests strict ordering of a probe against a value. CBankData at 00c2eed0 builds the CBankRecordList<CEventRecord> in CBankProcessor.h at +0x20 through 00c306d0, which installs 012b4bd8. AddEvent 00c2e8d0 reads its leading criteria CString, compared through 00c0bce0.
// The existing local CString declaration supplies Compare, absent from engine/CString.h.
class CString{public:char* m_pchData;int Compare(const char*)const;operator const char*()const{return m_pchData;}};
class CUnprovenArrayComparator{public:virtual int EqualValue(const void*,const void*)=0;virtual int LessValue(const void*,const void*)=0;virtual int EqualKey(const void*,const void*)=0;virtual int LessKey(const void*,const void*)=0;virtual ~CUnprovenArrayComparator(){}};
class CEventCriteriaComparator:public CUnprovenArrayComparator{public:virtual int EqualValue(const void*,const void*);virtual int LessValue(const void*,const void*);virtual int EqualKey(const void*,const void*);virtual int LessKey(const void*,const void*);};
int CEventCriteriaComparator::LessKey(const void* left,const void* right){const CString* first=(const CString*)left;const CString* second=(const CString*)right;bool result=first->Compare(*second)<0;return result;}

static const CString* expectedFirst;static const char* expectedSecond;static int calls,bad;int CString::Compare(const char* text)const{if(this!=expectedFirst||text!=expectedSecond)bad=1;++calls;return strcmp(m_pchData,text);}
int CEventCriteriaComparator::EqualValue(const void*,const void*){return 0;}
int CEventCriteriaComparator::LessValue(const void*,const void*){return 0;}
int CEventCriteriaComparator::EqualKey(const void*,const void*){return 0;}
int main(){char a[]="alpha",b[]="beta",c[]="alpha",d[]="";char* words[]={a,b,c,d};CEventCriteriaComparator compare;bool ok=true;for(int i=0;i<4;++i)for(int j=0;j<4;++j){CString first,second;first.m_pchData=words[i];second.m_pchData=words[j];expectedFirst=&first;expectedSecond=second.m_pchData;int value=compare.LessKey(&first,&second);ok=ok&&!bad&&value==(strcmp(words[i],words[j])<0?1:0);}ok=ok&&calls==16;puts(ok?"00c30270_TEST PASS":"00c30270_TEST FAIL");return ok?0:1;}