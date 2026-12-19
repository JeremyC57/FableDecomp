// C3DAnimFileSaver scalar deleting destructor: the base destructor CChunkedFileSaver::~CChunkedFileSaver (0x00AA7580; Ego_r.pdb ??1CChunkedFileSaver@@UAE@XZ)
// called directly, then operator delete when bit 0 of the flags is set; returns the object
class CChunkedFileSaver {          // Ego_r.pdb CChunkedFileSaver (12 bytes)
public:
    virtual ~CChunkedFileSaver();  // 0x00AA7580
protected:
    char SupportedFileType[5];
};

struct C3DAnimFileSaver : public CChunkedFileSaver {   // derived saver (its implicit destructor reduces to the base call)
};

void operator delete(void*);

void* __fastcall C3DAnimFileSaver_scalar_deleting_destructor(C3DAnimFileSaver* saver, int edx_unused, unsigned int flags)
{
    saver->CChunkedFileSaver::~CChunkedFileSaver();
    if (flags & 1)
        operator delete(saver);
    return saver;
}
