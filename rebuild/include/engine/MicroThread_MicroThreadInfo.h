#ifndef FABLE_ENGINE_MICROTHREAD_MICROTHREADINFO_H
#define FABLE_ENGINE_MICROTHREAD_MICROTHREADINFO_H
// MicroThread::MicroThreadInfo, 8 bytes, class table 0x0129B928 of three slots. Ego_r.pdb and FableWin.pdb: the default constructor is written and public, the destructor
// written, virtual and protected, Dead private at +0x04. DeleteMicroThread (0x009D8640) deletes an object of it, so it is a friend here; a PDB does not record friends.
#include "rebuild_abi.h"
#include "fable_compiler.h"
#ifdef FABLE_RETAIL_MICROTHREADDETAILS
#include "engine/CArray.h"
#ifdef FABLE_PORTABLE
#include "engine/MicroThreadSleep.h"
#endif
#endif
namespace MicroThread {
class MicroThreadInfo {
public:
    MicroThreadInfo();
    virtual void MarkAsDead();                                           // slot 0  0x009D8630
    virtual unsigned int MicroThreadStackSize() const = 0;               // slot 1
protected:
#ifdef FABLE_RETAIL_MICROTHREADDETAILS
    virtual ~MicroThreadInfo() { }                                       // expanded in 0x009D85F0 and 0x009D88D0
#else
    virtual ~MicroThreadInfo();                                          // slot 2  0x009D85F0
#endif
private:
    friend void FABLE_FASTCALL DeleteMicroThread(MicroThreadInfo* thread);
    bool Dead;                                                           // +0x04
};
#ifdef FABLE_RETAIL_MICROTHREADDETAILS
// Opt-in (row 0x009D88D0): class table 0x0129B938, 0x14 bytes. FableWin.pdb and Ego_d.pdb; the class record of Ego_r.pdb marks the destructor as the compiler's.
class MicroThreadDetails : public MicroThreadInfo {
public:
    virtual unsigned int MicroThreadStackSize() const;                   // slot 1  0x009D8890
#ifdef FABLE_PORTABLE
    // Portable build: release the thread's context (engine/MicroThreadSleep.h); the matching build has the compiler's destructor.
    ~MicroThreadDetails() { if (!Stack.empty()) fable_portable::MicroThreadRelease(&Stack[0]); }
#endif
    std::vector<unsigned char> Stack;                                    // +0x08
};
#endif
}
FABLE_STATIC_ASSERT_AT(20, sizeof(MicroThread::MicroThreadInfo) == 0x8);
#endif // FABLE_ENGINE_MICROTHREAD_MICROTHREADINFO_H
