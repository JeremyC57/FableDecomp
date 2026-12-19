class CChunkedFileSaver                         // the saver base class (vftable 0x0129E46C); its destructor 0x00AA7580 is out of line
{
public:
    virtual ~CChunkedFileSaver();               // Ego_r + Ego_d ??1CChunkedFileSaver@@UAE@XZ
};

struct C3DMeshFileSaver : CChunkedFileSaver {
};
void operator delete(void*);

void* __fastcall C3DMeshFileSaver_scalar_deleting_destructor(C3DMeshFileSaver* saver, int edx_unused, unsigned int flags)
{
    saver->CChunkedFileSaver::~CChunkedFileSaver();   // the base destructor 0x00AA7580, called directly (the derived destructor adds nothing)
    if (flags & 1)
        operator delete(saver);
    return saver;
}