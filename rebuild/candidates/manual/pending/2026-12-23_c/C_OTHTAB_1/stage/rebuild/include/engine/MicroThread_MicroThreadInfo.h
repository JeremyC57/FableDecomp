#ifndef FABLE_ENGINE_MICROTHREAD_MICROTHREADINFO_H
#define FABLE_ENGINE_MICROTHREAD_MICROTHREADINFO_H
// MicroThread::MicroThreadInfo, 8 bytes, class table 0x0129B928 of three slots. Ego_r.pdb and FableWin.pdb: the default constructor is written and public, the destructor
// written, virtual and protected, Dead private at +0x04. DeleteMicroThread (0x009D8640) deletes an object of it, so it is a friend here; a PDB does not record friends.
#include "rebuild_abi.h"
#include "fable_compiler.h"
namespace MicroThread {
class MicroThreadInfo {
public:
    MicroThreadInfo();
    virtual void MarkAsDead();                                           // slot 0  0x009D8630
    virtual unsigned int MicroThreadStackSize() const = 0;               // slot 1
protected:
    virtual ~MicroThreadInfo();                                          // slot 2  0x009D85F0
private:
    friend void FABLE_FASTCALL DeleteMicroThread(MicroThreadInfo* thread);
    bool Dead;                                                           // +0x04
};
}
FABLE_STATIC_ASSERT(sizeof(MicroThread::MicroThreadInfo) == 0x8);
#endif // FABLE_ENGINE_MICROTHREAD_MICROTHREADINFO_H
