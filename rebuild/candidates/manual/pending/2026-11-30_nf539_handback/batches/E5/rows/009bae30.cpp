// CPersistContext::CPersistContext(CMemoryDataInputStream* loadStream, bool) -- binary-load context: Mode 2, the input stream, no output stream or definition manager, CRC check off
// Leaf: ??0CPersistContext@@QAE@AAVCMemoryDataInputStream@@_N@Z
// NF539 (2026-11-30; item 4, NF533-1 screen): the self ??0CPersistContext@@QAE@PAVCMemoryDataInputStream@@_N@Z respelled to the PDB spelling ??0CPersistContext@@QAE@AAVCMemoryDataInputStream@@_N@Z (the one the
//   table binds here; engine/CPersistContext.h declares it so). R489-3: the parameter is never null-tested, reassigned or indexed; the same pushed address.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009BAE30, length 29 bytes (+ int3 padding).
// Callees: none -- the out-of-line Init(CMemoryDataInputStream*, bool) @ 0x009BAA30 (the same five stores, `ret 8`,
// landed as 0x009BAA30) is inlined; the bool argument is not read by the release body.
// Shape: `mov eax,ecx`, the stream stored first, one zero register (ecx) for +0x28, +0x00 and the byte +0x15, the
// Mode immediate scheduled between; `ret 8`.
// Layout: CPersistContext from the PDB (Ego_r.pdb, 0x2c bytes); no engine header exists, so a local model is used.
class CDefinitionManager;
class CSymbolMap;
class CStringParser;
class CCharString;
class CMemoryDataInputStream;
class CDataOutputStream;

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

    void Init(CMemoryDataInputStream* loadStream, bool)
    {
        PLoadStream = loadStream;
        Mode = 2;
        PSaveStream = 0;
        PDefinitionManager = 0;
        UseCRCCheck = false;
    }
    CPersistContext(CMemoryDataInputStream& loadStream, bool useCRCCheck);
};

CPersistContext::CPersistContext(CMemoryDataInputStream& loadStream, bool useCRCCheck)
{
    Init(&loadStream, useCRCCheck);
}