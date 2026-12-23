// CAIStateGroup_GazeAtWork: class body of headers/CAIStateGroup_GazeAtWork.h (complete header there)
class CAIStateGroup_GazeAtWork : public CAIStateGroup_Gaze {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
protected:
    virtual CThingBuilding *GetOwner();
    virtual bool IsRunnable();
    virtual bool InitCreaturePosition();

protected:
#ifdef FABLE_RETAIL_CAISTATEGROUP_GAZEATWORK_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x008FDC07 CAIStateGroup_GazeAtWork::Alloc, which tail-jumps to it): the out-of-line default
    // constructor 0x009182D0 ??0CAIStateGroup_GazeAtWork@@QAE@XZ (Ego_r.pdb + FableWin.pdb; public) and the static factory
    // ?Alloc@CAIStateGroup_GazeAtWork@@SIPAVCAIStateGroupBase@@XZ (Ego_r.pdb + FableWin.pdb). Declarations only, no layout change.
public:
    CAIStateGroup_GazeAtWork();                                           // 0x009182D0
    static class CAIStateGroupBase* FABLE_FASTCALL Alloc();
#endif
};

struct CAIStateGroup_GazeAtWork {
#ifdef FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
static CCharString FABLE_FASTCALL GetName(); static CAIStateGroupBase* FABLE_FASTCALL Alloc();
#endif
    void*         __vftable;                                 // +0x00 vptr, or first dword of a flattened base subobject
    long          f4;                                        // +0x04 retail-only long (previous header)
    unsigned char _pad_0x08[0x28];                           // +0x08
};
