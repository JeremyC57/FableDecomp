// CPersistContext::TransferSubComponentSaveText(const char* name, CPersistContext_TransferableSubComponentGenericType& subComponent) -- text save of a sub-component: "<name>." then the sub-component's own text
// Leaf: ?TransferSubComponentSaveText@CPersistContext@@IAEXPBDAAVCPersistContext_TransferableSubComponentGenericType@@@Z
// Naming (PLAN5 agent A, P4A_C7I): PDB spelling ?TransferSubComponentSaveText@CPersistContext@@IAEXPBDAAVCPersistContext_TransferableSubComponentGenericType@@@Z
//   (Ego_r.pdb + FableWin.pdb; placed by Ego_r object order and the FableWin caller match of 0x00455F3C TransferSubComponent<CTCNoiseDef>):
//   protected, the sub-component by reference as the global CPersistContext_TransferableSubComponentGenericType (the type the landed
//   TransferSubComponentLoadText 0x009BBCC0 takes). Was ...@@QAEXPBDPAUTransferableSubComponentGenericType@1@@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009BADA0, length 42 bytes (+ int3 padding).
// Callees: CCharString::operator+=(const char*) @ 0x0099F100 twice on PStringToSaveTo (+0x20); the sub-component's
// virtual slot 0 (`call [edx]`) with this context. Literal "." @ 0x01238794.
// Shape: the name argument is loaded before `push esi`; PStringToSaveTo re-read from +0x20 per append; the virtual call
// takes only the context; `ret 8`.
// Layout: CPersistContext from the PDB (Ego_r.pdb, 0x2c bytes); no engine header exists, so a local model is used.
class CDefinitionManager;
class CSymbolMap;
class CStringParser;
class CCharString { public:
    void* PStringData;
    const CCharString& operator+=(const char* text);      // 0x0099F100
};
class CMemoryDataInputStream;
class CDataOutputStream;

class CPersistContext;
class CPersistContext_TransferableSubComponentGenericType {   // the sub-component's generic view (Ego_r.pdb / FableWin.pdb parameter type)
public:
    virtual void TransferSaveText(CPersistContext* context);   // slot 0
};

// CPersistContext (0x2c bytes, PDB layout Ego_r.pdb; no engine header, HAND_OWNED in engine/INDEX.tsv)
class CPersistContext { public:
    CDefinitionManager*     PDefinitionManager;           // +0x00
    CSymbolMap*             PSymbolMap;                   // +0x04
    CStringParser*          PParser;                      // +0x08
    void (__cdecl*          ErrorCallback)(CCharString*); // +0x0c
    CCharString*            PStringToClean;               // +0x10
    bool                    UseDefaults;                  // +0x14
    bool                    UseCRCCheck;                  // +0x15
    bool                    SingleTransfer;               // +0x16
    bool                    Finished;                     // +0x17
    long                    Mode;                         // +0x18 EMode: 0 text load, 1 text save, 2 binary load, 3 binary save
    bool                    Binary;                       // +0x1c
    CCharString*            PStringToSaveTo;              // +0x20
    CMemoryDataInputStream* PLoadStream;                  // +0x24
    CDataOutputStream*      PSaveStream;                  // +0x28

protected:
    void TransferSubComponentSaveText(const char* name, CPersistContext_TransferableSubComponentGenericType& subComponent);
};

void CPersistContext::TransferSubComponentSaveText(const char* name, CPersistContext_TransferableSubComponentGenericType& subComponent)
{
    *PStringToSaveTo += name;
    *PStringToSaveTo += ".";
    subComponent.TransferSaveText(this);
}