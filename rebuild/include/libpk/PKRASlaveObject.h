#ifndef FABLE_LIBPK_PKRASLAVEOBJECT_H
#define FABLE_LIBPK_PKRASLAVEOBJECT_H
// The two kinds of pending read of libpk's RA master object. When a read ends, the callback PKRASlaveCallback calls OnComplete, which
//   reports to the owner and deletes the slave.
//   PKRASlaveObject, 8 bytes: class table 0x012B93D4, two slots (no type descriptor); the constructor 0x00C62E20 and the destructor
//   0x00C62E10 store it. The next word, 0x012B93DC, is the table of PKRASlaveCallback.
//   PKRASlaveObject_Local, 0x1C bytes: class table 0x012B938C, two slots, then text. It reads into a buffer of its own and copies the part
//   that was asked for to its destination.
//   Names: libpk has no PDB; the classes are named after their file strings ".\PKRASlaveObject.cpp" (0x00C62E60) and
//   ".\PKRASlaveObject_Local.cpp" (0x00C62C70), the members are descriptive.
class PKRACMasterObject;                                     // ".\PKRACMasterObject.cpp"
class PKRASlaveObject {
public:
    PKRASlaveObject(void* owner);                            // 0x00C62E20
    virtual ~PKRASlaveObject();                              // 0x00C62E10; slot 0 is the deleting destructor 0x00C62F30
    virtual void OnComplete(bool success, long flags);       // slot 1, 0x00C62E40
    PKRACMasterObject* m_pOwner;                             // +0x04
};
class PKRASlaveObject_Local : public PKRASlaveObject {
public:
    PKRASlaveObject_Local(void* owner, unsigned long count, unsigned long size, unsigned long offset, void* dest);   // 0x00C62C70
    virtual ~PKRASlaveObject_Local();                        // 0x00C62BB0; slot 0 is the deleting destructor 0x00C62DF0
    virtual void OnComplete(bool success, long flags);       // slot 1, 0x00C62C30
    void* GetBuffer();                                       // 0x00C62C20
    unsigned long  m_count;                                  // +0x08 bytes to read, the size of the buffer
    unsigned long  m_size;                                   // +0x0C bytes to copy
    unsigned long  m_offset;                                 // +0x10 first of them in the buffer
    unsigned char* m_pBuffer;                                // +0x14
    void*          m_pDest;                                  // +0x18
};

#endif
