#ifndef FABLE_LIBPK_PKRASLAVECALLBACK_H
#define FABLE_LIBPK_PKRASLAVECALLBACK_H
// PKRASlaveCallback (libpk, PKRASlaveObject.cpp): the read callback of the RA slave objects, 4 bytes, no data members.
//   Class table 0x012B93DC, one slot (no type descriptor); the constructor 0x00C62F50 stores it.
//   It is an IUserCallback: the master object passes it to the reader where 0x00C32060 passes its own (0x00C4C8B0, 0x00C4CAB0). The table of the
//   interface is never stored: a base without data and with one pure function leaves no store in the constructor.
//   Names: libpk has no PDB; class and object are descriptive.
#include "libpk/IUserCallback.h"
class PKRASlaveCallback : public IUserCallback {
public:
    virtual void ReplyToUser(bool success, void* message);   // slot 0, 0x00C62E60: `message` is the slave object the read was started for
};
extern PKRASlaveCallback g_RASlaveCallback;                  // 0x0139CA38, defined by the row 0x00C62E60

#endif
