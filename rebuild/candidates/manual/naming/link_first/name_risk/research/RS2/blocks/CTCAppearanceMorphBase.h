// CTCAppearanceMorphBase: class body of headers/CTCAppearanceMorphBase.h (complete header there)
class CTCAppearanceMorphBase : public CTCBase {
// Functions the rows call on this class, as FableWin.pdb declares them.
public:
    CTCAppearanceMorphBase(CThing &);
private:
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    class CMeshMorphSet;
    virtual ETCInterfaceType GetInterfaceType() const;
protected:
    virtual void DoMorphUpdate();
public:
    virtual CTCAppearanceMorphBase::CMeshMorphSet *GetMeshTextureMorphs() const = 0;

public:
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_APPEARANCE_MORPH; }
    void UploadTextureMorphsToEngine(CIEngine& engine, const std::set<long>* morphs, bool, float);   // 0x006CA7F0
#ifdef FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
    // NF62 opt-in (2026-11-17, rows 0x00722270 ??_G / 0x007222B0 CCountedPointer<..>::DeleteData): the nested Ego_r.pdb classes
    // CTCAppearanceMorphBase::CMeshMorphSet (MeshParts +0, OriginalMeshTextureMorphs +0x0C; retail 0x18, Ego_r 0x20) and
    // CMeshMorphSet::CMeshMorphSetParts (MeshIndex +0, TextureMorphs +4; retail 0x10, Ego_r 0x14), with the user destructor
    // ??1CMeshMorphSet@CTCAppearanceMorphBase@@QAE@XZ (Ego_r.pdb) inline. Needs FABLE_RETAIL_CENGINETEXTUREMORPHSET (engine/CEngineTextureMorph.h).
    class CMeshMorphSet {
    public:
        class CMeshMorphSetParts {
        public:
            unsigned long MeshIndex;                          // +0x00
            CEngineTextureMorphSet TextureMorphs;             // +0x04
        };
        ~CMeshMorphSet() { }
        CArray<CMeshMorphSetParts> MeshParts;                 // +0x00
        CEngineTextureMorphSet OriginalMeshTextureMorphs;     // +0x0C
    };
#endif
};
