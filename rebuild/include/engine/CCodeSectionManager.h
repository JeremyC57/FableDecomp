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
#ifdef FABLE_RETAIL_CCODESECTIONMANAGER_REMOVESECTION
    // DEF72 opt-in (2026-12-09, run ccsim; row 0x00CB5B90 ~CScriptInfoManager): the by-value-name member at 0x009F03B0 the destructor calls for
    // every CodeSectionNames entry. The name is DESCRIPTIVE (in neither PDB; the landed self row 0x009F03B0 spells it RemoveSection, still
    // inside a made-up namespace CodeSections). Declaration only.
    void RemoveSection(CCharString name);                               // 0x009F03B0
#endif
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
FABLE_STATIC_ASSERT_AT(29, sizeof(CCodeSectionManager)==0x2c);
#endif
