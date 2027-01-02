#ifndef FABLE_ENGINE_CSMALLVECTOR_H
#define FABLE_ENGINE_CSMALLVECTOR_H
// NEW shared header (AUTH22, 2026-11-22; first user row 0x0066B370 CTCSoundPlayer::PlayAllSoundEvents).
// CSmallVector<T,N>: a GLOBAL template in both debug PDBs (FableWin.pdb ?begin@?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@QAEPAVCEvent@NAnimationEvents@@XZ,
// ?end@.., ?size@..QBEJXZ, ?empty@.., ?erase@.., ?resize@..QAEXJABVCEvent@NAnimationEvents@@@Z; Ego_d.pdb TPI
// `CSmallVector<NAnimationEvents::CEvent,32>`, sizeof 8: protected Start +0x00 (T*), Size +0x04 (int)). The landed rows of the
// animation-events TU model it locally with the same two members (0x006F9820, 0x006FADE0 resize).
// Only the members the first user needs. Bodies: inline in retail. The destructor's body is INFERRED from its expansion
// (0x0066BA0B..0x0066BA24: `test eax,eax ; je ; push eax ; call operator delete[] 0x00BFEB1C ; add esp,4`, then Start = 0, Size = 0);
// begin / end are the pointer pair (0x0066B70B `mov eax,[Start]`, 0x0066B715 `lea ecx,[eax+Size*8]`).
#include "rebuild_abi.h"
#ifdef FABLE_RETAIL_CSMALLVECTOR_SCHAR_SIZE
#define FABLE_CSMALLVECTOR_SCHAR_SIZE_APPLIED   // read by engine/CThingComponentSet.h (include-order guard)
#endif
#ifdef FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE
void* __cdecl operator new[](unsigned int);                             // 0x00BFEB22 (MSVCR71 ??_U@YAPAXI@Z)
#endif
void __cdecl operator delete[](void*);                                  // 0x00BFEB1C (MSVCR71 ??_V@YAXPAX@Z)
template <class T, long N> class CSmallVector {
public:
    CSmallVector() : Start(0), Size(0) { }
#ifdef FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#if defined(FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE) || defined(FABLE_RETAIL_CSMALLVECTOR_PUSH_BACK)
    CSmallVector(const CSmallVector& other) : Start(0), Size(0) { Copy(other); }
#else
    CSmallVector(const CSmallVector&);
#endif
    CSmallVector& operator=(const CSmallVector& other) { if (&other != this) Copy(other); return *this; }
#ifndef FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE
protected:
    void Copy(const CSmallVector& other);
#endif
public:
#endif
#ifdef FABLE_RETAIL_CSMALLVECTOR_PUSH_BACK
    // Opt-in (row 0x006FA3F0 NAnimationEvents::CManager::AddEventToAnim; with FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29): the
    // (n, value) constructor and push_back, expanded there around the out-of-line Allocate 0x006FAFE0 and resize 0x006FADE0.
    // FableWin.pdb ?push_back@?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@QAEXABVCEvent@NAnimationEvents@@@Z (home 0x006FAEC0).
    CSmallVector(unsigned long n, const T& value) : Start(0), Size(0) { Allocate(n, value); }
    void resize(long n, const T& fill);
    void push_back(const T& value) { resize(Size + 1, T()); Start[Size - 1] = value; }
protected:
    void Allocate(unsigned long n, const T& value);
public:
#endif
#if defined(FABLE_RETAIL_CSMALLVECTOR_CLEAR_CALLS) && defined(FABLE_RETAIL_CSMALLVECTOR_CLEAR_OUTOFLINE_ONE)
#error FABLE_RETAIL_CSMALLVECTOR_CLEAR_CALLS and FABLE_RETAIL_CSMALLVECTOR_CLEAR_OUTOFLINE_ONE are two forms of one destructor
#endif
#ifdef FABLE_RETAIL_CSMALLVECTOR_CLEAR_OUTOFLINE_ONE
    // Opt-in (row 0x009D3100): the destructor calls Clear out of line. FableWin.pdb ?Clear@?$CSmallVector@..IAEXXZ (protected). Declaration only.
    ~CSmallVector() { Clear(); }
protected:
    void Clear();
public:
#elif defined(FABLE_RETAIL_CSMALLVECTOR_CLEAR_CALLS)
    // Opt-in (the units 0x0044C160, 0x0066C000 and 0x00A7BF70), two parts, both as in FableWin.exe: the destructor and the public clear call the protected Clear; the release
    // expands Clear in them. Needs FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE, which has the body of Clear. clear: FableWin.pdb ?clear@?$CSmallVector@PBVCANavQuadTreeNode@@$07@@QAEXXZ.
    // With this destructor VC7.1 writes Clear, ~CSmallVector, clear, the order of Fable.exe; with the one below, which has the body itself, ~CSmallVector comes first.
    ~CSmallVector() { Clear(); }
    void clear() { Clear(); }
#else
    ~CSmallVector() { delete [] Start; Start = 0; Size = 0; }
#endif
#ifdef FABLE_RETAIL_CSMALLVECTOR_ERASE_ONE
    T* erase(T* position);   // opt-in (row 0x008709F0): both PDBs, out of line in retail. Declaration only.
#endif
    T* begin() { return Start; }
    T* end() { return Start + Size; }
#ifdef FABLE_RETAIL_CSMALLVECTOR_CARRAY
    // Opt-in (row 0x008707A0 CThingComponentSet::TransferBinaryIn): FableWin.pdb ?GetAsCArray@?$CSmallVector@VCEntry@CThingComponentSet@@$07@@QAEPAVCEntry@CThingComponentSet@@XZ,
    // ?GetByteSize@..QBEJXZ and ?GetZeroSizeArray@..IAEPAVCEntry@CThingComponentSet@@XZ, inline in retail: an empty vector gives its own address. Members only: no layout change.
    T* GetAsCArray() { return Size > 0 ? Start : GetZeroSizeArray(); }
    long GetByteSize() const { return Size * sizeof(T); }
protected:
    T* GetZeroSizeArray() { return (T*)this; }
public:
#endif
#ifdef FABLE_RETAIL_CSMALLVECTOR_CONST_ACCESS
    // Opt-in (agent BEH18 request, 2026-12-06, row 0x004CA930 CThing::CreateFromDef): FableWin.pdb (one PDB set)
    // ?size@?$CSmallVector@VCEntry@CThingComponentSet@@$07@@QBEJXZ and ??A?$CSmallVector@VCEntry@CThingComponentSet@@$07@@QBEABVCEntry@CThingComponentSet@@K@Z,
    // inline in retail (0x004CA965 `movsx eax,byte ptr [esi+3Dh]`, 0x004CA984 `mov ecx,[esi+39h] ; mov edx,[ecx+edi]`). Members only: no layout change.
#ifdef FABLE_RETAIL_EMBEDDED_ANIMATION_EVENTS_PASS33
    const T* begin() const { return Start; }
    const T* end() const { return Start + Size; }
#endif
    long size() const { return Size; }
    const T& operator[](unsigned long index) const { return Start[index]; }
#endif
#ifdef FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE
    // Opt-in (row 0x006F9F90 NAnimationEvents::CManager::LoadBinary): FableWin.pdb ?resize@?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@
    // QAEXJABVCEvent@NAnimationEvents@@@Z, the body of the landed row 0x006FADE0, visible but kept out of line: retail calls it, and VC7.1
    // then knows that neither the vector's nor the default event's address is kept. Members only, no layout change.
#ifdef _MSC_VER
    __declspec(noinline)
#endif
    void resize(long n, const T& fill) {
        if (n > 0) {
            T* next = new T[n];
            for (int i = 0; i < Min(n, GetSize()); ++i)
                next[i] = Start[i];
            int extra = n - Size;
            if (extra <= 0x7fffffff) {
                if (extra > 0)
                    for (int j = 0; j < n - Size; ++j)
                        next[Size + j] = fill;
                Clear();
                Start = next;
                Size = n;
            }
        }
        else
            Clear();
    }
    T& operator[](unsigned long index) { return Start[index]; }
#ifdef FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE_PUSH_BACK
    // Opt-in (row 0x006FB640 for_each over CGetEventsFilteredByTime; off by default): push_back (home 0x006FAEC0) expanded around the
    // visible resize above; FABLE_RETAIL_CSMALLVECTOR_PUSH_BACK declares resize only and cannot be combined with this block.
    void push_back(const T& value) { resize(Size + 1, T()); Start[Size - 1] = value; }
#endif
protected:
    // FableWin.pdb ?Clear@..IAEXXZ, ?Allocate@..IAEXK@Z (retail 0x006FB110), ?Copy@..IAEXABV1@@Z (0x006FB5C0): the landed bodies.
    // GetSize and Min: descriptive, the spellings of the landed row 0x006FADE0.
    long GetSize() const { return Size; }
    static const long& Min(const long& a, const long& b) { return a < b ? a : b; }
    void Clear() { delete[] Start; Start = 0; Size = 0; }
    void Allocate(unsigned long n) { Clear(); Start = new T[n]; Size = n; }
#ifdef _MSC_VER
    __declspec(noinline)
#endif
    void Copy(const CSmallVector& other) {
        Allocate(other.Size);
        for (unsigned long i = 0; i < other.Size; ++i)
            Start[i] = other.Start[i];
    }
public:
#endif
protected:
    T*  Start;                                                           // +0x00
#ifdef FABLE_RETAIL_CSMALLVECTOR_SCHAR_SIZE
    // Opt-in (agent DEF12, 2026-12-06, row 0x006772D0 CThingBaseDef::CThingBaseDef via engine/CThingComponentSet.h): Ego_r.pdb types Size as
    // `signed char` in every N=8 instantiation (CSmallVector<CThingComponentSet::CEntry,8>, <CCharString,8>, <CANavQuadTreeNode const *,8>; packed,
    // sizeof 8) and `int` only in CSmallVector<NAnimationEvents::CEvent,32>. Retail 0x006772D0 inlines the ctor as `mov [esi+39h],eax ;
    // mov [esi+3Dh],al` (Start dword, Size byte). Same offsets and sizeof 8; for a TU whose instantiations are all N=8.
    signed char Size;                                                    // +0x04
#else
    int Size;                                                            // +0x04
#endif
};
#endif // FABLE_ENGINE_CSMALLVECTOR_H
