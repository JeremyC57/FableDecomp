#ifndef FABLE_LIBPK_PKRASLAVECALLBACK_H
#define FABLE_LIBPK_PKRASLAVECALLBACK_H
// PKRASlaveCallback (libpk, PKRASlaveObject.cpp): the read callback of the RA slave objects, 4 bytes, no data members.
//   Class table 0x012B93DC, one slot (no type descriptor); the constructor 0x00C62F50 stores it.
//   Its slot has the form of the landed interface IUserCallback (0x00C32060, table 0x012B32CC). The exe shows no base class: the constructor
//   stores one table only. Names: libpk has no PDB; class and object are descriptive, ReplyToUser is the slot's name in IUserCallback.
class PKRASlaveCallback {
public:
    virtual void ReplyToUser(bool success, void* message);   // slot 0, 0x00C62E60: `message` is the slave object the read was started for
};
extern PKRASlaveCallback g_RASlaveCallback;                  // 0x0139CA38, defined by the row 0x00C62E60

#endif
