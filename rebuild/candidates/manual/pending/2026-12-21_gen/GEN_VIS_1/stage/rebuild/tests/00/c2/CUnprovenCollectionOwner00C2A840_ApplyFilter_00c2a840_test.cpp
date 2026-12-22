#include <stdio.h>
#include "libpk/CResourceWorldVisitor.h"
#ifdef _MSC_VER
#define NOINLINE __declspec(noinline)
#else
#define NOINLINE __attribute__((noinline))
#endif
class CReleaseEmitterVisitor:public CResourceWorldVisitor{public:void* m_owner;NOINLINE CReleaseEmitterVisitor(void*);virtual void Visit(CResourceWorld*);};CReleaseEmitterVisitor::CReleaseEmitterVisitor(void* p){m_owner=p;}
class CUnprovenVisitorCollection_00C2A840{public:virtual void UnknownSlot0(){}virtual void UnknownSlot1(){}virtual void UnknownSlot2(){}virtual void UnknownSlot3(){}virtual void UnknownSlot4(){}virtual void UnknownSlot5(){}virtual void UnknownSlot6(){}virtual void UnknownSlot7(){}virtual void UnknownSlot8(){}virtual void UnknownSlot9(){} virtual void Apply(CResourceWorldVisitor&);};class CAgentA_00c2c8f0{public:unsigned char _unmodeled00[152];CUnprovenVisitorCollection_00C2A840 Collection;void Handle(void*);};void CAgentA_00c2c8f0::Handle(void* argument){CReleaseEmitterVisitor visitor(argument);Collection.Apply(visitor);}
static CUnprovenVisitorCollection_00C2A840* expected;static void* expectedArg;static int invoked,bad;void CReleaseEmitterVisitor::Visit(CResourceWorld* p){if(p!=expectedArg || m_owner!=expectedArg)bad=1;++invoked;}void CUnprovenVisitorCollection_00C2A840::Apply(CResourceWorldVisitor& visitor){if(this!=expected)bad=1;visitor.Visit((CResourceWorld*)expectedArg);}int main(){CAgentA_00c2c8f0 object;int argument;expected=&object.Collection;expectedArg=&argument;object.Handle(&argument);if(invoked!=1 || bad)goto fail;expectedArg=0;object.Handle(0);if(invoked!=2 || bad)goto fail;puts("00c2a840_TEST PASS");return 0;fail:puts("00c2a840_TEST FAIL");return 1;}
