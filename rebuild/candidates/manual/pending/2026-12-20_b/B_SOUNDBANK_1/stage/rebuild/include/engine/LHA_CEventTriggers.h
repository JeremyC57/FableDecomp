#ifndef FABLE_ENGINE_LHA_CEVENTTRIGGERS_H
#define FABLE_ENGINE_LHA_CEVENTTRIGGERS_H
// LHA::CEventTriggers, slot 8 of LHA::CSystem. FableWin.pdb and Ego_r.pdb class records: eight pure slots, 4 bytes; the names, the order and
// the prototypes are theirs.
#include "engine/LHA_CET.h"
namespace LHA {
class CDriver;
class CEventTriggers {
public:
    class CCallback {
    public:
        virtual void NumericEventTrigger(unsigned int id) = 0;
        virtual void TextEventTrigger(unsigned int hash, const char* text) = 0;
    };
    virtual unsigned int GetHashCode(const char* text) = 0;
    virtual CDriver* GetDriver(const CET& event, unsigned int subEvent, unsigned int variation) = 0;
    virtual int GetSubEventCount(const CET& event) = 0;
    virtual int GetVariationCount(const CET& event, unsigned int subEvent) = 0;
    virtual float GetRange(const CET& event) = 0;
    virtual int GetEventTriggers(CBank* bank, CCallback& callback) = 0;
    virtual int GetTextEventTriggerCount(CBank* bank) = 0;
    virtual int GetNumEventTriggerCount(CBank* bank) = 0;
};
}
#endif
