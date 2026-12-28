class CCPPointerInfo;
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CPredicate_And.h"
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
namespace NScript {
template<class P1,class P2> inline CPredicate_And<P1,P2>::CPredicate_And(const P1& first, const P2& second) : Predicate1(first), Predicate2(second) { }
}
inline CScriptThing::~CScriptThing() { }
namespace NScript {
namespace {
typedef CPredicate_And<CPredicate_And<CPredicate_And<CPredicate_And<CIsThingAlive, CIsThingAlive>, CIsThingAlive>, CIsThingAlive>, CIsThingAlive> Own;
typedef CPredicate_And<CIsThingAlive, CIsThingAlive> And2;
typedef CPredicate_And<CPredicate_And<CIsThingAlive, CIsThingAlive>, CIsThingAlive> And3;
typedef CPredicate_And<CPredicate_And<CPredicate_And<CIsThingAlive, CIsThingAlive>, CIsThingAlive>, CIsThingAlive> And4;
template <class T> T* MakeCopy(const T& other) { return new T(other); }
template <int Round> class CStep { public: virtual void Next(CIsThingAlive& alive, And2& two, And3& three, And4& four, Own& own); };
#pragma inline_depth(0)
template <> inline void CStep<5>::Next(CIsThingAlive& alive, And2& two, And3& three, And4& four, Own& own) { three.And3::~And3(); four.And4::~And4(); own.Own::~Own(); MakeCopy(three); MakeCopy(four); MakeCopy(own); }
#pragma inline_depth()
template <> inline void CStep<4>::Next(CIsThingAlive& alive, And2& two, And3& three, And4& four, Own& own) {  new CStep<5>; }
#pragma inline_depth(0)
template <> inline void CStep<3>::Next(CIsThingAlive& alive, And2& two, And3& three, And4& four, Own& own) { alive.CIsThingAlive::~CIsThingAlive(); two.And2::~And2(); new And3(two, alive); new CStep<4>; }
#pragma inline_depth()
template <> inline void CStep<2>::Next(CIsThingAlive& alive, And2& two, And3& three, And4& four, Own& own) {  new CStep<3>; }
CPredicateBase* First(const CScriptThing& thing) { new CStep<2>; return new CIsThingAlive(thing); }
}
void* Reference() { return (void*)&First; }
}
