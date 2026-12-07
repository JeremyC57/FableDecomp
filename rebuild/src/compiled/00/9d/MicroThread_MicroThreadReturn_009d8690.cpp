// MicroThread::MicroThreadReturn() -- where a micro thread's entry function returns to: mark the running thread dead, then sleep for ever
//   (SwitchToMicroThread 0x009D87F0 sees IsDead() and never switches back to it)
// Leaf: ?MicroThreadReturn@MicroThread@@YIXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D8690, 23 bytes, __fastcall, no arguments, never returns (no `ret`: the body ends in
//   the loop's `jmp`). The `lea ebx,[ebx+0]` at 0x009D869A is VC7.1's /O2 alignment padding for the loop head 0x009D86A0, not code.
// Identity: Ego_r.pdb 0x00B2B9C0 + FableWin.pdb 0x02F6CA60 ?MicroThreadReturn@MicroThread@@YIXXZ, each after MicroThreadSleep and
//   MicroThreadSleep(int) (= retail 0x009D8650 / 0x009D8680); Ego_d.pdb lib_microthread.obj order DeleteMicroThread / MicroThreadSleep /
//   MicroThreadReturn / SwitchToMicroThread; reloc_bindings (CreateMicroThread 0x009D8710 pushes it as the entry's return address).
// Global 0x013CA894 = PActiveScript (R56-4): Ego_d.pdb S_LDATA32 PActiveScript in lib_microthread.obj, type
//   MicroThread::MicroThreadDetails* (one PDB, used as proven). A TU-static of retail's lib_microthread TU, which holds this function,
//   so the row declares it `static` as retail did; VC7.1 names a static datum `_PActiveScript`, the spelling the other binders
//   0x009D87F0 / 0x009D8890 use (run uMT).
// Classes (PDB): MicroThreadInfo = {vptr, bool Dead (+4)}, slot 0 ?MarkAsDead@MicroThreadInfo@MicroThread@@UAEXXZ (0x009D8630,
//   Ego_r + FableWin), slot 1 MicroThreadStackSize, slot 2 the protected virtual dtor (??1MicroThreadInfo@MicroThread@@MAE@XZ);
//   MicroThreadDetails : MicroThreadInfo adds the STLport vector<unsigned char> Stack (+8; 12 bytes in retail), modelled as 0x009D87F0 does.
// Callees: MarkAsDead through slot 0 (`call [eax]`), MicroThreadSleep() 0x009D8650 (the stack switch, engine/MicroThreadSleep.h).
namespace std
{
    template <class _Tp> class allocator { };

    template <class _Tp, class _Alloc = allocator<_Tp> >
    class vector
    {
    public:
        _Tp* _M_start;
        _Tp* _M_finish;
        _Tp* _M_end_of_storage;
    };
}

namespace MicroThread
{
    class MicroThreadInfo
    {
    public:
        virtual void MarkAsDead();                          // slot 0, 0x009D8630
        virtual unsigned int MicroThreadStackSize() const = 0;
    protected:
        virtual ~MicroThreadInfo();
    public:
        bool Dead;                                          // +0x04
    };

    class MicroThreadDetails : public MicroThreadInfo
    {
    public:
        virtual unsigned int MicroThreadStackSize() const;   // 0x009D8890
        virtual ~MicroThreadDetails();
        std::vector<unsigned char> Stack;                   // +0x08
    };

    static MicroThreadDetails* PActiveScript;               // 0x013CA894 (TU-static, Ego_d S_LDATA32)

    void __fastcall MicroThreadSleep();                     // 0x009D8650

    void __fastcall MicroThreadReturn()
    {
        PActiveScript->MarkAsDead();
        for (;;)
            MicroThreadSleep();
    }
}