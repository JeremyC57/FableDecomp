#ifndef FABLE_LIBPK_CMESSAGEQUEUE_H
#define FABLE_LIBPK_CMESSAGEQUEUE_H
// The queue behind the instance mailboxes (descriptive): GetCount is slot 2 of its class table; four mailboxes call it under their lock.
struct CMessageQueue {
    virtual void v00();
    virtual void v01();
    virtual long GetCount();                       // slot 2
};
#endif
