// CChunkedFileSaver::~CChunkedFileSaver() -- the saver base's virtual destructor: nothing to release, so only the vptr is re-installed
// Leaf: ??1CChunkedFileSaver@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AA7580, thiscall (`mov dword ptr [ecx], offset vftable ; ret`).
// Identity: Ego_r.pdb (0x00C1BD60, after ??0CChunkedFileSaver@@QAE@PBD@Z 0x00C1BD40) and FableWin.pdb (0x034690B0) ??1CChunkedFileSaver@@UAE@XZ; the scalar deleting
//   destructors of the two savers derived from it, C3DAnimFileSaver (0x00A9A2C0) and C3DMeshFileSaver (0x00A9CE00), call it.
// Layout: Ego_r.pdb CChunkedFileSaver (12 bytes: vptr, char SupportedFileType[5]).
class CChunkedFileSaver {
public:
    virtual ~CChunkedFileSaver();
protected:
    char SupportedFileType[5];     // +0x04
};

CChunkedFileSaver::~CChunkedFileSaver()
{
}
