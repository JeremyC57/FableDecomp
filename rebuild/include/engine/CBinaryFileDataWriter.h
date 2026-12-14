#ifndef FABLE_ENGINE_CBINARYFILEDATAWRITER_H
#define FABLE_ENGINE_CBINARYFILEDATAWRITER_H
class CAFile;
// The single Write slot at 0122ed7c forwards to CAFile slot 4 on the file at +4.
class CBinaryFileDataWriter {
public:
    explicit CBinaryFileDataWriter(CAFile* file) : File(file) {}
    ~CBinaryFileDataWriter() {}
    virtual bool Write(const void* data, unsigned long size);
private:
    CAFile* File;
};
#endif
