// MicroThread::DeleteMicroThread: deletes a micro thread through its virtual destructor (slot 2); a null pointer is allowed.
// Leaf: ?DeleteMicroThread@MicroThread@@YIXPAVMicroThreadInfo@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D8640, length 12 bytes (+ int3 padding).
// Evidence: Ego_r.pdb 0x00B2B970 and FableWin.pdb 0x02F6C9B0; the callers are ~CSuspendableProcessMicrothread 0x00A44620 and Restart 0x00A447D0.
#define FABLE_FASTCALL __fastcall
namespace MicroThread {
    class MicroThreadInfo {
    public:
        virtual void MarkAsDead();                          // slot 0
        virtual unsigned int MicroThreadStackSize() const = 0;   // slot 1
        virtual ~MicroThreadInfo();                         // slot 2
    };

    void FABLE_FASTCALL DeleteMicroThread(MicroThreadInfo* thread)
    {
        delete thread;
    }
}
