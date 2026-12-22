#ifndef FABLE_LIBPK_PKCTHREAD_H
#define FABLE_LIBPK_PKCTHREAD_H
// PKCThread -- libpk's thread object (descriptive; libpk has no PDB or RTTI, the name is the landed Join 0x00C2A2A0's). Base class of the
// worker threads with the class tables 0x012B4010 and 0x012B4024.
struct CClass_00c36140 {                             // the member's class is not known
    ~CClass_00c36140();                            // 0x00C36140
    unsigned char m_body[0xc];
};
class PKCThread {
public:
    virtual ~PKCThread();                          // slot 0; 0x00C2A2D0
    virtual long ProcessNextRequest();             // slot 1; 0x00C2A260 (returns 0; the two worker threads override it)
    CClass_00c36140 m_member;                      // +0x04
};
// The two worker threads (descriptive: their ProcessNextRequest rows are landed under these names). Their destructors are compiler-generated.
class PKCWorkerThread : public PKCThread {         // class table 0x012B4010
public:
    virtual long ProcessNextRequest();             // slot 1; 0x00C26B20
};
class PKCStreamWorkerThread : public PKCThread {   // class table 0x012B4024
public:
    virtual long ProcessNextRequest();             // slot 1; 0x00C26F80
};
#endif
