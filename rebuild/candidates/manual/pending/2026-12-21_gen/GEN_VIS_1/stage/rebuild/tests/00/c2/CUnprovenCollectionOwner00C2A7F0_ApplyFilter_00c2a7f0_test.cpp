#include <stdio.h>
#include "libpk/CResourceWorldVisitor.h"
#ifdef _MSC_VER
#define NOINLINE __declspec(noinline)
#else
#define NOINLINE __attribute__((noinline))
#endif
class CAllocateEmitterVisitor:public CResourceWorldVisitor{public:void* m_owner;NOINLINE CAllocateEmitterVisitor(void*);virtual void Visit(CResourceWorld*);};CAllocateEmitterVisitor::CAllocateEmitterVisitor(void* p){m_owner=p;}
class CUnprovenVisitorCollection_00C2A7F0{public:virtual void UnknownSlot0(){}virtual void UnknownSlot1(){}virtual void UnknownSlot2(){}virtual void UnknownSlot3(){}virtual void UnknownSlot4(){}virtual void UnknownSlot5(){}virtual void UnknownSlot6(){}virtual void UnknownSlot7(){}virtual void UnknownSlot8(){}virtual void UnknownSlot9(){} virtual void Apply(CResourceWorldVisitor&);};class CDispatcherA_00c2c7e0{public:unsigned char _unmodeled00[152];CUnprovenVisitorCollection_00C2A7F0 Collection;void Register(void*);};void CDispatcherA_00c2c7e0::Register(void* argument){CAllocateEmitterVisitor visitor(argument);Collection.Apply(visitor);}
static CUnprovenVisitorCollection_00C2A7F0* expected;static void* expectedArg;static int invoked,bad;void CAllocateEmitterVisitor::Visit(CResourceWorld* p){if(p!=expectedArg || m_owner!=expectedArg)bad=1;++invoked;}void CUnprovenVisitorCollection_00C2A7F0::Apply(CResourceWorldVisitor& visitor){if(this!=expected)bad=1;visitor.Visit((CResourceWorld*)expectedArg);}int main(){CDispatcherA_00c2c7e0 object;int argument;expected=&object.Collection;expectedArg=&argument;object.Register(&argument);if(invoked!=1 || bad)goto fail;expectedArg=0;object.Register(0);if(invoked!=2 || bad)goto fail;puts("00c2a7f0_TEST PASS");return 0;fail:puts("00c2a7f0_TEST FAIL");return 1;}
