#ifndef FABLE_ENGINE_CPERSISTCONTEXT_TRANSFERABLESUBCOMPONENT_H
#define FABLE_ENGINE_CPERSISTCONTEXT_TRANSFERABLESUBCOMPONENT_H
// CPersistContext_TransferableSubComponent<T>: the wrapper that CPersistContext::TransferSubComponent<T> hands to the text loader and the text writer.
// Ego_r.pdb and FableWin.pdb name the three private overrides for T = CTCNoiseDef (class table 0x012338FC: 0x00455FA0, 0x00455FA8, 0x00455FB4), FableWin.pdb
// also the constructor. Ego_r.pdb: member at +4. Needs FABLE_RETAIL_DEF_CLASS_BASE (T is a CDefClassBase).
#include "engine/CPersistContext_TransferableSubComponentGenericType.h"
template <class T> class CPersistContext_TransferableSubComponent : public CPersistContext_TransferableSubComponentGenericType {
public:
    CPersistContext_TransferableSubComponent(T& value) : TransSubComponent(&value) { }
private:
    virtual void Transfer(CPersistContext& context) { TransSubComponent->Transfer(context); }
    virtual bool AreDefaultValsApplied() { return TransSubComponent->AreDefaultValsApplied(); }
    virtual void SetDefaulValsApplied(bool value) { TransSubComponent->SetDefaultValsApplied(value); }
    T* TransSubComponent;                                     // +0x04
};
#endif
