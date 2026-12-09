// MicroThread::CreateMicroThread(void (*)(void*), void*) -- allocate a MicroThreadDetails whose saved stack image is the initial frame MicroThreadSleep will pop: SEH chain head, four zero registers, the entry point as return address, MicroThreadReturn as the entry's return address, then the entry argument
// Leaf: ?CreateMicroThread@MicroThread@@YIPAVMicroThreadInfo@1@Q6AXPAX@ZQAX@Z
// Run mtd also: the frame image is passed as const unsigned char*, so the callee reference is 0x009B3630's landed self
//   ??$_M_range_insert@PBE@?$vector@EV?$allocator@E@std@@@std@@QAEXPAEPBE1ABUforward_iterator_tag@1@@Z (was the PAE instantiation, another spelling).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D8710, length 125 bytes.
// PDB (FableWin): ?CreateMicroThread@MicroThread@@YIPAVMicroThreadInfo@1@Q6AXPAX@ZQAX@Z -- __fastcall, entry in ecx,
// argument in edx, returns the new MicroThreadInfo*.
// Classes (PDB): MicroThreadInfo = {vptr, bool Dead}; MicroThreadDetails : MicroThreadInfo (vtable 0x0129B938) adds
// the STLport vector<unsigned char> Stack at +8; 0x14 bytes, scalar operator new 0x00BFEA1A.
// Callee: STLport vector<unsigned char>::_M_range_insert(iterator, const unsigned char*, const unsigned char*,
// const forward_iterator_tag&) (0x009B3630, out of line), reached through the inline insert / _M_insert_dispatch.
// Globals: MicroThread::DummyExceptionBlock (0x0139650C, a {-1, 0} SEH record) and MicroThreadReturn (0x009D8690,
// marks the active thread dead and sleeps forever).
// Shape: Dead is stored before the derived vtable (the base constructor's own vtable store is dead), the vector's
// three zero pointers after it; the iterator-category tag temporary lives in the high byte of the frame word
// below the 0x20-byte image (`lea eax,[esp+0Fh]`, pushed first); the image's zero words reuse the null-test zero.
// Portable build (FABLE_PORTABLE, engine/MicroThreadSleep.h): the new thread's Stack holds its own context and stack instead of
// retail's fabricated register frame; the matching build is unchanged.
// Run mtd4 (agent DEF67, 2026-12-09): MicroThreadInfo's MarkAsDead and destructor are given their inline bodies, so this unit emits the two
//   COMDATs its vftables name with retail's bytes: ?MarkAsDead@MicroThreadInfo@MicroThread@@UAEXXZ (0x009D8630, `mov byte ptr [ecx+4],1 ; ret`) and
//   ??_GMicroThreadInfo@MicroThread@@MAEPAXI@Z (0x009D85F0, which stores the vptr 0x0129B928 inline, no destructor call). Before, the out-of-line
//   declarations made this unit's ??_GMicroThreadInfo call an undefined ??1 (not retail's bytes). CreateMicroThread's own bytes are unchanged.
#include "engine/MicroThreadSleep.h"
extern void* __cdecl operator new(unsigned int size);   // 0x00BFEA1A

namespace std
{
    struct input_iterator_tag { input_iterator_tag() {} };
    struct forward_iterator_tag : public input_iterator_tag { forward_iterator_tag() {} };
    struct bidirectional_iterator_tag : public forward_iterator_tag { bidirectional_iterator_tag() {} };
    struct random_access_iterator_tag : public bidirectional_iterator_tag { random_access_iterator_tag() {} };
    struct __false_type { __false_type() {} };

    template <class _Tp> class allocator { };

    template <class _Tp, class _Alloc = allocator<_Tp> >
    class vector
    {
    public:
        typedef _Tp* iterator;
        _Tp* _M_start;
        _Tp* _M_finish;
        _Tp* _M_end_of_storage;

        vector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) { }
        iterator begin() { return _M_start; }

        template <class _InputIterator>
        void insert(iterator __pos, _InputIterator __first, _InputIterator __last)
        {
            _M_insert_dispatch(__pos, __first, __last, __false_type());
        }
        template <class _InputIterator>
        void _M_insert_dispatch(iterator __pos, _InputIterator __first, _InputIterator __last, const __false_type&)
        {
            _M_range_insert(__pos, __first, __last, random_access_iterator_tag());
        }
        template <class _ForwardIterator>
        void _M_range_insert(iterator __pos, _ForwardIterator __first, _ForwardIterator __last,
                             const forward_iterator_tag&);                       // 0x009B3630
    };
}

namespace MicroThread
{
    class MicroThreadInfo
    {
    public:
        MicroThreadInfo() : Dead(false) { }
        virtual void MarkAsDead() { Dead = true; }          // slot 0, 0x009D8630 (COMDAT of this unit; row 0x009D8630)
        virtual unsigned int MicroThreadStackSize() const = 0;
    protected:
        virtual ~MicroThreadInfo() { }                      // inline: ??_GMicroThreadInfo 0x009D85F0 stores the vptr itself (row 0x009D85F0)
    public:
        bool Dead;                                          // +0x04
    };

    class MicroThreadDetails : public MicroThreadInfo
    {
    public:
        MicroThreadDetails() { }
        virtual unsigned int MicroThreadStackSize() const;   // 0x009D8890
        virtual ~MicroThreadDetails();
        std::vector<unsigned char> Stack;                  // +0x08
    };

    struct CDummyExceptionBlock { void* Next; void* Handler; };
    extern CDummyExceptionBlock DummyExceptionBlock;        // 0x0139650C
    void __fastcall MicroThreadReturn();                    // 0x009D8690

    // The register image MicroThreadSleep pops on the first switch into the thread.
    struct SInitialStackFrame
    {
        CDummyExceptionBlock* ExceptionChain;   // popped into fs:[0]
        unsigned long Edi, Esi, Ebp, Ebx;
        void (*Entry)(void*);                   // MicroThreadSleep's `ret` lands here
        void (__fastcall *Return)();            // the entry's return address
        void* Argument;                         // the entry's argument
    };

    MicroThreadInfo* __fastcall CreateMicroThread(void (* const entry)(void*), void* const argument)
    {
        MicroThreadDetails* details = new MicroThreadDetails;
#ifdef FABLE_PORTABLE
        details->Stack.insert(details->Stack.begin(), fable_portable::MicroThreadZeroImage(),
                              fable_portable::MicroThreadZeroImage() + fable_portable::MicroThreadImageBytes());
        fable_portable::MicroThreadInit(details->Stack.begin(), entry, argument, MicroThreadReturn);
        return details;
#else
        SInitialStackFrame frame;
        frame.ExceptionChain = &DummyExceptionBlock;
        frame.Edi = 0;
        frame.Esi = 0;
        frame.Ebp = 0;
        frame.Ebx = 0;
        frame.Entry = entry;
        frame.Return = MicroThreadReturn;
        frame.Argument = argument;
        details->Stack.insert(details->Stack.begin(), (const unsigned char*)&frame, (const unsigned char*)(&frame + 1));
        return details;
#endif
    }
}