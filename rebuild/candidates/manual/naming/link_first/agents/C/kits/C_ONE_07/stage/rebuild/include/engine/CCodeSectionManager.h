#ifndef FABLE_ENGINE_CCODESECTIONMANAGER_H
#define FABLE_ENGINE_CCODESECTIONMANAGER_H
#include "engine/CTBaseSingleton.h"
#include "fable_string.h"
#include "stlport/fable_map.h"

class CCodeSectionManager : public CTBaseSingleton<CCodeSectionManager> {
public:
    CCodeSectionManager();
#ifndef FABLE_RETAIL_CCODESECTIONMANAGER_IMPLICIT_DTOR   // opt-in (row 0x009F1560): the compiler's own destructor, as the type records of Ego_r.pdb and FableWin.pdb say
    virtual ~CCodeSectionManager();
#endif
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
#ifdef FABLE_RETAIL_CCODESECTIONMANAGER_DEREGISTERSECTION
    // DEF73 opt-in (2026-12-09, run dereg; rows 0x009F03B0 and its caller 0x00CB5B90): the real name of the member at 0x009F03B0, Ego_r.pdb +
    // FableWin.pdb ?DeregisterSection@CCodeSectionManager@@QAEXVCCharString@@@Z (the descriptive RemoveSection above is superseded; its
    // opt-in is kept only because header changes are add-only). Declaration only.
    void DeregisterSection(CCharString short_name);                     // 0x009F03B0
#endif
#ifdef FABLE_RETAIL_CCODESECTIONMANAGER_SETENABLESECTIONLOADING
    // Add-only opt-in (missing-code kit MC1_GCONSOLE_1, row 0x00413880 GConsoleEnableCodeSectionLoading): Ego_r.pdb + FableWin.pdb
    // ?SetEnableSectionLoading@CCodeSectionManager@@QAEX_N@Z, out of line in retail at 0x009F0140 (`mov al,[esp+4] ; mov [ecx+28h],al ;
    // ret 4`: stores SectionLoadingEnabled +0x28; the row there defines this spelling since kit MC1_GCONSOLE_1).
    // Declaration only.
    void SetEnableSectionLoading(bool enable);                          // 0x009F0140
#endif
#ifdef FABLE_RETAIL_CCODESECTIONMANAGER_DEBUGINFO
    // Add-only opt-in (kit K3_SHARED, row 0x009F00F0): the struct ?GetDebugInfoByIndex@CCodeSectionManager@@QAE?AUCDebugInfo@1@J@Z returns
    // (Ego_r.pdb + FableWin.pdb; FableWin has its constructors and its destructor). Layout from the retail copy constructor 0x009F0110: two strings,
    // a byte, a dword. The member names are descriptive (the same four as CSectionDesc). No layout change of the manager.
    struct CDebugInfo {
        CCharString ShortName;                                          // +0x00
        CCharString LongName;                                           // +0x04
        bool Loaded;                                                    // +0x08
        long Size;                                                      // +0x0C
    };
#endif
#ifndef FABLE_RETAIL_CCODESECTIONMANAGER_CSECTIONDESC_PUBLIC
    // K5 opt-in (row 0x009F1040, the map's insert_unique): leaves the nested CSectionDesc public, because VC7.1 RTM checks the access of
    // the element type in the row's explicit instantiation. Access only: no name and no layout changes. For rows without the class's members.
private:
#endif
#ifdef FABLE_RETAIL_CCODESECTIONMANAGER_GETSECTIONDESC
    // DEF73 opt-in (run dereg): CSectionDesc as the PDBs mangle it (a struct: UCSectionDesc@CCodeSectionManager@@ in every map instance and in
    // ?GetSectionDesc@CCodeSectionManager@@AAEAAUCSectionDesc@1@K@Z, Ego_r.pdb + FableWin.pdb), and the private accessor at 0x009F0240.
    struct CSectionDesc {
#else
    class CSectionDesc {
    public:
#endif
        CCharString ShortName;
        CCharString LongName;
        bool Loaded;
        long Size;
    };
#ifdef FABLE_RETAIL_CCODESECTIONMANAGER_GETSECTIONDESC
    CSectionDesc& GetSectionDesc(unsigned long handle);                 // 0x009F0240
#endif
    std::map<CCharString,unsigned long> ShortNameToHandle;
    std::map<CCharString,unsigned long> LongNameToHandle;
    std::map<unsigned long,CSectionDesc> SectionDesc;
    bool SectionLoadingEnabled;
};
FABLE_STATIC_ASSERT_AT(29, sizeof(CCodeSectionManager)==0x2c);
#endif
