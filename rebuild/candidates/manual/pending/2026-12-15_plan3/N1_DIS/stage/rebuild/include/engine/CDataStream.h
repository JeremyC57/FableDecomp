#ifndef FABLE_RETAIL_HEADER_CDATASTREAM
#define FABLE_RETAIL_HEADER_CDATASTREAM
#include "engine/CBaseClassNonCopyable.h"
class CDataStream : public CBaseClassNonCopyable {
#ifdef FABLE_RETAIL_CDATASTREAM_CTOR
    // Per-TU opt-in (kit N1_DIS, the lib_data_stream unit 0x00993B50): Ego_r / FableWin ??0CDataStream@@IAE@XZ, protected and user-declared,
    //   out of line at 0x00993AF0 (lib_data_stream.obj proc 1). Declaration only; other TUs keep the implicit inline ctor.
protected:
    CDataStream();                                                       // 0x00993AF0
#endif
public:
    virtual ~CDataStream();
    virtual void SetPosition(unsigned long)=0;
    virtual unsigned long GetPosition() const=0;
    virtual void Close()=0;
};
#endif
