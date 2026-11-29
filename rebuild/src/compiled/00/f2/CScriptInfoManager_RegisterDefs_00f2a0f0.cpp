// CScriptInfoManager::RegisterDefs() -- register the three script definition classes (CScriptDef, CCutsceneDef, CRegionScriptDef) with the global definition manager
// Leaf: ?RegisterDefs@CScriptInfoManager@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F2A0F0, length 220 bytes (`ret`).
// PDB: ?RegisterDefs@CScriptInfoManager@@IAEXXZ.
// Callees: GFGetPDefinitionManager @ 0x00CD3EF0, CCharString(const char*, long) @ 0x0099EBF0, CCharString(const CCharString&)
// @ 0x0099EC30, CDefinitionManager::AddDefClass(const CDefClassInit&) @ 0x009B0AC0, ~CCharString @ 0x0099EAE0; the def
// allocators @ 0x00F29F40 (CScriptDef), 0x00F2A0D0 (CCutsceneDef), 0x00F29FA0 (CRegionScriptDef) (unlabelled in the
// manifest; named after the class they are registered for).
// Layout: Ego_r.pdb CDefClassInit (8 bytes): CCharString Name +0, CDefClassBase* (*AllocFunc)() +4.
// Shape: the manager is fetched once into esi; each registration is one full expression -- an IMPLICIT CCharString
// conversion of the literal (re-addressed with `lea` for the copy; an explicit temporary reuses eax), a CDefClassInit temporary copying it (copy constructor out of line, the allocator stored after it),
// AddDefClass by reference, then the two strings destroyed in reverse order of construction.
class CCharString { public:
    void* m_pData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    CCharString(const CCharString& other);             // 0x0099EC30
    ~CCharString();                                    // 0x0099EAE0
};
class CDefClassBase;
class CDefClassInit { public:
    CCharString     Name;                              // +0x00
    CDefClassBase* (*AllocFunc)();                     // +0x04
    CDefClassInit(const CCharString& name, CDefClassBase* (*allocFunc)()) : Name(name), AllocFunc(allocFunc) { }
};
class CDefinitionManager {
public:
    void AddDefClass(const CDefClassInit& init);       // 0x009B0AC0
};
CDefinitionManager* GFGetPDefinitionManager();         // 0x00CD3EF0

// Naming (NF487 gen): 0x00F2A0D0 ?Alloc@CCutsceneDef@@SIPAVCDefClassBase@@XZ (was ?AllocCCutsceneDef@@YAPAVCDefClassBase@@XZ, STATIC+ADDR); 0x00F29FA0 ?Alloc@CRegionScriptDef@@SIPAVCDefClassBase@@XZ (was ?AllocCRegionScriptDef@@YAPAVCDefClassBase@@XZ, STATIC+ADDR); 0x00F29F40 ?Alloc@CScriptDef@@SIPAVCDefClassBase@@XZ (was ?AllocCScriptDef@@YAPAVCDefClassBase@@XZ, STATIC+ADDR)
class CScriptDef { public: static CDefClassBase * __fastcall Alloc(void); };  /* NF481: PDB declaration (bodiless, r3) */                      // 0x00F29F40
class CCutsceneDef { public: static CDefClassBase * __fastcall Alloc(void); };  /* NF481: PDB declaration (bodiless, r3) */                    // 0x00F2A0D0
class CRegionScriptDef { public: static CDefClassBase * __fastcall Alloc(void); };  /* NF481: PDB declaration (bodiless, r3) */                // 0x00F29FA0

class CScriptInfoManager {
public:
protected:
    void RegisterDefs();   // NF35: Ego_r + FableWin access/const spelling (see the Leaf line)
public:
};

void CScriptInfoManager::RegisterDefs()
{
    CDefinitionManager* manager = GFGetPDefinitionManager();
    manager->AddDefClass(CDefClassInit("CScriptDef", reinterpret_cast<CDefClassBase * (__cdecl *)()>(&CScriptDef::Alloc)));
    manager->AddDefClass(CDefClassInit("CCutsceneDef", reinterpret_cast<CDefClassBase * (__cdecl *)()>(&CCutsceneDef::Alloc)));
    manager->AddDefClass(CDefClassInit("CRegionScriptDef", reinterpret_cast<CDefClassBase * (__cdecl *)()>(&CRegionScriptDef::Alloc)));
}