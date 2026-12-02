// std::find_if over CTCEnemy's const list of CIntelligentPointer<const CThing>, with the CIsIntelligentPointerToThing predicate
// Leaf: ??$find_if@U?$_List_iterator@V?$CIntelligentPointer@$$CBVCThing@@@@U?$_Const_traits@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@VCIsIntelligentPointerToThing@@@std@@YI?AU?$_List_iterator@V?$CIntelligentPointer@$$CBVCThing@@@@U?$_Const_traits@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@0@U10@0VCIsIntelligentPointerToThing@@@Z
// Retail: Fable.exe 0x0076D810, 51 bytes, `ret 0Ch`: the STLport 4.6 find_if(first, last, pred) with the input-iterator __find_if
// expanded into it. Its only call site is CTCEnemy::IsEnemyOf 0x0076CCE0 (+0x2E), `std::find_if(AllyThings.begin(), AllyThings.end(),
// CIsIntelligentPointerToThing(thing))` on the const member list, so the iterator is the list's const_iterator (_Const_traits) and the
// predicate is the by-value one-reference CIsIntelligentPointerToThing. FableWin.pdb names the same instance in its own STL:
// 0x02607A60 ??$find_if@V?$_List_const_iterator@...CIntelligentPointer@$$CBVCThing...@std@@VCIsIntelligentPointerToThing@@@std@@YI...
// (const iterator, CIsIntelligentPointerToThing, __fastcall), with the predicate's ctor 0x02607270 and operator() 0x02607FA0.
// The opt-ins are the subset of CTCEnemy::IsEnemyOf's (the retail TU that instantiates it) these headers need; find_if is spelled
// FABLE_FASTCALL in stlport/fable_algorithm.h, so no /Gr is needed. IsEnemyOf's /Gr object emits this COMDAT byte-equal too.
#define FABLE_RETAIL_CTCENEMY_ISENEMYOF_PASS30
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CIsIntelligentPointerToThing.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"

namespace std {
template list<CIntelligentPointer<const CThing> >::const_iterator FABLE_FASTCALL
find_if(list<CIntelligentPointer<const CThing> >::const_iterator, list<CIntelligentPointer<const CThing> >::const_iterator,
        CIsIntelligentPointerToThing);
}
// ---- Behaviour harness (wfm4 ENEMY unit, R-WFM4-1 form) ----
// Everything above this line is the row source 0x0076D810 byte for byte: the explicit instantiation of std::find_if for the const
// iterator of std::list<CIntelligentPointer<const CThing> > with CIsIntelligentPointerToThing, on the shared engine headers. The
// harness builds real lists of real intelligent pointers to things (zeroed storage typed as the engine CThing; find_if makes no
// call on a thing) and logs every CBaseIntelligentPointer::GetPItem resolution, so the checks see the search order and the stop.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
typedef std::list<CIntelligentPointer<const CThing> > ThingList;
static const CBaseIntelligentPointer* resolved[16];
static int resolutions, failures;
static void check(bool ok, const char* what) { if (!ok) { printf("check failed: %s\n", what); ++failures; } }
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    if (resolutions >= 16) abort();
    resolved[resolutions++] = this; return (CBaseObject*)PData;
}
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { PData = (CBaseObjectPointer*)item; }
template<class T> struct Storage {
    union { double align; void* pointer; char bytes[sizeof(T)]; } u;
    T& get() { return *reinterpret_cast<T*>(u.bytes); }
};
static Storage<CThing> a, b, c, d;
// Runs find_if over `list` for `thing`; returns the index of the hit (list size when none) and checks that the search resolved the
// elements in order, from the first up to and including the hit, and no further.
static int search(const ThingList& list, const CThing& thing) {
    resolutions = 0;
    ThingList::const_iterator hit = std::find_if(list.begin(), list.end(), CIsIntelligentPointerToThing(thing));
    int index = 0, size = 0;
    ThingList::const_iterator it;
    for (it = list.begin(); it != list.end() && it != hit; ++it) ++index;
    for (it = list.begin(); it != list.end(); ++it) ++size;
    check(it == list.end(), "list walk");
    check(resolutions == (index < size ? index + 1 : size), "one resolution per element visited, stop at the hit");
    int k = 0;
    for (it = list.begin(); k < resolutions; ++it, ++k) check(resolved[k] == &*it, "elements resolved front to back");
    if (index < size) check((const CThing*)(*hit).GetPItem() == &thing, "hit holds the thing");
    return index;
}
int main() {
    memset(&a, 0, sizeof a); memset(&b, 0, sizeof b); memset(&c, 0, sizeof c); memset(&d, 0, sizeof d);
    ThingList empty, list;
    list.push_back(CIntelligentPointer<const CThing>(&a.get()));
    list.push_back(CIntelligentPointer<const CThing>(0));
    list.push_back(CIntelligentPointer<const CThing>(&b.get()));
    list.push_back(CIntelligentPointer<const CThing>(&a.get()));
    list.push_back(CIntelligentPointer<const CThing>(&c.get()));
    check(search(empty, a.get()) == 0, "empty list: end, no resolution");
    check(search(list, a.get()) == 0, "first match wins (a is at 0 and 3)");
    check(search(list, b.get()) == 2, "b at 2, the dead pointer at 1 is skipped");
    check(search(list, c.get()) == 4, "c at the back");
    check(search(list, d.get()) == 5, "absent thing: end after every element");
    ThingList one; one.push_back(CIntelligentPointer<const CThing>(&d.get()));
    check(search(one, d.get()) == 0, "single element hit");
    check(search(one, a.get()) == 1, "single element miss");
    if (failures) { printf("0076d810_TEST FAIL (%d)\n", failures); return 1; }
    puts("0076d810_TEST PASS");
    return 0;
}
