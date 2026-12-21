// CCountedPointer_006409a0::Reset(T*) -- drop the shared count block (destroying the object on last reference), then adopt the new object
// Leaf: ?Reset@?$CCountedPointer@VCLightInfo@CTCLight@@@@QAEXPAVCLightInfo@CTCLight@@@Z
// Name fix (PB1, kit PB1_HDRHOME_2): self respelt from ?Reset@CCountedPointer_006409a0@@QAEXPAX@Z to the FableWin.pdb spelling
//   ?Reset@?$CCountedPointer@VCLightInfo@CTCLight@@@@QAEXPAVCLightInfo@CTCLight@@@Z that the landed caller(s) already bind (wrong binding:
//   they bound a non-row pick-any copy). The row emits the body from the copy owner 0x00641020's own declarations as the explicit
//   instantiation of the member template; comdat_cmp IDENTICAL to 0x00641020's copy, grade RELOCATION_MATCH.
// Cleanup: carries the copy owner's row-local model of CRGBColour, CPersistContext, CTCBase, CTCLight (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00641EB0, oracle length 103 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov eax,[esi+4] ; test eax,eax ; je A ; dec dword ptr [eax] ; mov eax,[esi+4] ; cmp dword ptr [eax],0 ; jne A ; mov ecx,[eax+8] ; call [eax+4] ; mov eax,[esi+4] ; push eax ; call operator delete ; add esp,4 ; A: mov eax,[esp+8] ; test eax,eax ; mov dword ptr [esi+4],0 ; mov [esi],eax ; je Z ; push 0Ch ; call operator new ; add esp,4 ; test eax,eax ; je N ; mov ecx,[esi] ; mov dword ptr [eax],1 ; mov dword ptr [eax+4],offset Destroy ; mov [eax+8],ecx ; mov [esi+4],eax ; pop esi ; ret 4 ; N: xor eax,eax ; mov [esi+4],eax ; Z: pop esi ; ret 4
// Intrusive-count smart pointer {object, count block}: the 12-byte count block holds the
// reference count, the per-type destroy function (0x006409A0, called with the object in ecx)
// and the object. Reset() decrements the old block (re-reading it after the decrement: the count
// is touched through a reference), destroys + frees it on zero, then adopts the new object by
// allocating a fresh block (operator new @ 0x00BFEA1A, null-checked; delete @ 0x00BFE9BC). The
// instantiation is named from the manifest label when unique, else from the destroy function.
// One of 74 bodies of this shape.
#include "engine/CCountedPointer.h"
#include "engine/CWorld.h"
class CRGBColour {                                       
public:
    unsigned char B, G, R, A;
    CRGBColour() { }
    CRGBColour(unsigned char r, unsigned char g, unsigned char b, unsigned char a) { Set(r, g, b, a); }
    void Set(unsigned char r, unsigned char g, unsigned char b, unsigned char a) { R = r; G = g; B = b; A = a; }
};
class CPersistContext {
public:
    unsigned char _pad00[0x18];
    long          Mode;                                  
    bool IsSaving() const { return Mode == 1 || Mode == 3; }
    template <class T> void Transfer(const char* name, T& value, const T& defaultValue);    
};
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#include "engine/CThing.h"
class CTCBase {
public:
    virtual void v00();
    CThing* ParentThing;                                 
protected:
    const CWorld& PeekWorld() const;                     
};
class CTCLight : public CTCBase {
public:
    class CLightInfo {                                   
    public:
        CRGBColour    Colour;                            
        float         InnerRadius;                       
        float         OuterRadius;                       
        float         Flicker;                           
        unsigned long LightingChannelsEffected;          
        bool          Inverted;                          
    };
    unsigned char                 _pad08[0x10 - 0x08];
    CCountedPointer<CLightInfo>   PLightInfo;            
    const void*                   PLightDef;             
    bool                          Active;                
    bool                          Overridden;            
    virtual void OnSerialise(CPersistContext& context, bool flag);
};

// Explicit instantiation of the shared-header template body: emits the pick-any COMDAT retail 0x00641EB0 is.
template void CCountedPointer<CTCLight::CLightInfo>::Reset(CTCLight::CLightInfo*);