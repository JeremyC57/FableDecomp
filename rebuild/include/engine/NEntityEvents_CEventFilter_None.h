#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTFILTER_NONE_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTFILTER_NONE_H
#ifdef FABLE_RETAIL_COMBAT_DIALOGUE_EVENTS_PASS32
namespace NEntityEvents {
class CEventBase;
// Both original PDBs record an empty class. FableWin records its const CEventBase pointer predicate.
class CEventFilter_None {
public:
    bool operator()(const CEventBase*) const { return true; }
};
}
#endif
#endif
