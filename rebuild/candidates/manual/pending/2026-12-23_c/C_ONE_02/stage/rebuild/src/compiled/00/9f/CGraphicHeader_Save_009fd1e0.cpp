// CGraphicDataBank::CGraphicHeader::Save(CDataOutputStream& stream) const -- the raw header, then the format's own description
// Leaf: ?Save@CGraphicHeader@CGraphicDataBank@@QBEXAAVCDataOutputStream@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FD1E0.
// Callees: the stream's virtual slot 4, Write(const void*, long) with 0x1c bytes, and CDataOutputStream::WritePixelFormat @ 0x00993F60.
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM_WRITEPIXELFORMAT_ONE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CGRAPHICDATABANK_SURFACECOMPOSITION
#define FABLE_RETAIL_CGRAPHICDATABANK_GRAPHICHEADER_SAVE
#include "engine/CDataOutputStream.h"
#include "engine/CGraphicDataBank.h"

void CGraphicDataBank::CGraphicHeader::Save(CDataOutputStream& stream) const
{
    stream.Write(this, sizeof(*this));
    stream.WritePixelFormat(PixelFormat);
}
