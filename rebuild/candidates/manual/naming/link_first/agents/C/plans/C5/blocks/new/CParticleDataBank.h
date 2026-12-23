// Complete class (bases, virtual functions in slot order, access and signatures from both PDBs; slot addresses from the retail table); off by default.
#ifdef FABLE_RETAIL_VT_CPARTICLEDATABANK
#ifndef FABLE_ENGINE_CPARTICLEDATABANK_H
#define FABLE_ENGINE_CPARTICLEDATABANK_H
#include "rebuild_abi.h"
class CBankFileDataTypeCount;
class CCharString;
class CDataOutputStream;
template<class> class CArray;
#ifndef FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#endif
#ifndef FABLE_RETAIL_NGAMETEXT_DATABANK_GROUPTEXT
#define FABLE_RETAIL_NGAMETEXT_DATABANK_GROUPTEXT
#endif
#include "engine/CBankFileAsync.h"
#ifndef FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST
#endif
#include "engine/CResourceBank.h"
namespace NParticleEngine {
class CParticleDataBank : public CBankFileAsync, public CResourceBank {
public:
    virtual ~CParticleDataBank();                                                                                            // slot 0
    virtual void Close();                                                                                                    // slot 5
protected:
    virtual unsigned long GetDataFormatVersion();                                                                            // slot 8
    virtual void NotifyBankSize(unsigned long, const CArray<CBankFileDataTypeCount>&);                                       // slot 10
    virtual bool IsDiskFile(unsigned long, unsigned long);                                                                   // slot 17
    virtual void PrepareDataForInclusion(unsigned long, const CArray<CCharString>&, unsigned long, unsigned long, CDataOutputStream&, CDataOutputStream&); // slot 20 (new)
public:   // members: size only
    unsigned char _body[0x7c];
};
}
#endif
#endif
