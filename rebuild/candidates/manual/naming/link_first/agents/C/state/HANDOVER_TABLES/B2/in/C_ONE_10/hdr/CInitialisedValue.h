#ifndef FABLE_ENGINE_CINITIALISEDVALUE_H
#define FABLE_ENGINE_CINITIALISEDVALUE_H
// A value with a start value, in the unnamed namespace of the shader statistics' source file. Ego_r.pdb layout: one member, Value; FableWin.pdb names the map
// std::map<std::pair<CCharString, CCharString>, CInitialisedValue<unsigned long, 0> > (tree functions 0x0098D120, 0x0098D320, 0x0098D910, 0x0098DBE0).
namespace {
template <class T, int Initial> class CInitialisedValue {
public:
    T Value;                                                 // +0x00
};
}
#endif
