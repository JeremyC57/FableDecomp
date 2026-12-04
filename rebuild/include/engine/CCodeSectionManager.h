#ifndef FABLE_ENGINE_CCODESECTIONMANAGER_H
#define FABLE_ENGINE_CCODESECTIONMANAGER_H
#include "engine/CTBaseSingleton.h"
#include "fable_string.h"
#include "stlport/fable_map.h"

class CCodeSectionManager : public CTBaseSingleton<CCodeSectionManager> {
public:
    CCodeSectionManager();
    virtual ~CCodeSectionManager();
    bool IsSectionRegisteredLongName(CCharString name);
    unsigned long GetHandleFromLongName(CCharString name);
    void LoadSection(unsigned long handle);
    void LoadSectionLongName(CCharString name) { LoadSection(GetHandleFromLongName(name)); }
    void UnloadSection(unsigned long handle);
private:
    class CSectionDesc {
    public:
        CCharString ShortName;
        CCharString LongName;
        bool Loaded;
        long Size;
    };
    std::map<CCharString,unsigned long> ShortNameToHandle;
    std::map<CCharString,unsigned long> LongNameToHandle;
    std::map<unsigned long,CSectionDesc> SectionDesc;
    bool SectionLoadingEnabled;
};
FABLE_STATIC_ASSERT(sizeof(CCodeSectionManager)==0x2c);
#endif
