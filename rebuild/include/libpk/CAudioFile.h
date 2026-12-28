#ifndef FABLE_LIBPK_CAUDIOFILE_H
#define FABLE_LIBPK_CAUDIOFILE_H
// Descriptive original-name-unavailable interface: native base vtable012B4F38.
// Slots are independently confirmed by the default/external file-handle adapters.
#ifdef FABLE_RETAIL_CAUDIOFILE_READREMOTE
struct IUserCallback;
#endif
class CAudioFile {
public:
    virtual bool GetSize(unsigned long* size)=0;
    virtual bool Read(unsigned long block,long blocks,void* size,void* dest,void* context,void* callback)=0;
    virtual unsigned long GetUnitSize()=0;
    virtual void Close()=0;
#ifdef FABLE_RETAIL_CAUDIOFILE_INLINE_DTOR
    virtual ~CAudioFile() { }                        // opt-in: written inline in the destructors of the files
#else
    virtual ~CAudioFile();
#endif
#ifdef FABLE_RETAIL_CAUDIOFILE_READREMOTE
    // Opt-in (row 0x00C3BF30, .\PKCFile.cpp): any range of bytes; the callback gets `context` back.
    bool ReadRemote(unsigned long offset, unsigned long size, void* dest, unsigned long context, IUserCallback* callback);
#endif
};
#endif
