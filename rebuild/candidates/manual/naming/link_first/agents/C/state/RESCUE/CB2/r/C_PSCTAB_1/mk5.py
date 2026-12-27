import glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; h=[]
for l in open(glob.glob(S+'wt_coord/rebuild/src/compiled/00/9c/*_009cc9f0.cpp')[0]).read().split('\n'):
    if not l.startswith('//'): break
    h.append(l)
open(S+'lanes/CB2/r/C_PSCTAB_1/e/009cc9f0.cpp','w').write('\n'.join(h)+'''
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#include "fable_string.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CDataOutputStream.h"
#include "engine/CBankFile.h"

class CBankStateBlock {                            // no shared header; table 0x0129C82C (FableWin.pdb names), as in 0x009CE5E0
public:
    virtual ~CBankStateBlock();                                  // slot 0
    virtual void GetDefault(CBankStateBlock& block);             // slot 1
    virtual unsigned long CreateCRC();                           // slot 2
};

void CBankFile::PrepareDataForInclusion(unsigned long, const CArray<CCharString>& filenames, unsigned long, const CCountedPointer<CBankStateBlock>, CDataOutputStream& data, CDataOutputStream&)
{
    CDiskFileWin32 file;
    file.Open(filenames[0].ToWideString(), FILE_ACCESS_READ, 4);
    unsigned long size = file.GetLength();
    CArray<unsigned char> buffer(size);
    file.Read(buffer.GetAsCArray(), size, 0);
    data.Write(buffer.GetAsCArray(), size);
    file.Close();
}
''')
