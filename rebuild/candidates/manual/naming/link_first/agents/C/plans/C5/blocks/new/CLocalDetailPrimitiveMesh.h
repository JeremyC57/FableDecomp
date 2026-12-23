// Complete class (bases, virtual functions in slot order, access and signatures from both PDBs; slot addresses from the retail table); off by default.
#ifdef FABLE_RETAIL_VT_CLOCALDETAILPRIMITIVEMESH
#ifndef FABLE_ENGINE_CLOCALDETAILPRIMITIVEMESH_H
#define FABLE_ENGINE_CLOCALDETAILPRIMITIVEMESH_H
#include "rebuild_abi.h"
class CDataInputStream;
class CDataOutputStream;
class CLocalDetailObjectCollectionType;
enum LOCAL_DETAIL_PRIMITIVE_TYPE;
struct CLocalDetailMemoryStats;
namespace NLocalDetailCache { class CSourceObject; }
#ifndef FABLE_RETAIL_VT_CLOCALDETAILPRIMITIVEBASE
#define FABLE_RETAIL_VT_CLOCALDETAILPRIMITIVEBASE
#endif
#include "engine/CLocalDetailPrimitiveBase.h"
class CLocalDetailPrimitiveMesh : public CLocalDetailPrimitiveBase {
public:
    virtual void AddObjectsToPrimitiveRenderer();                                                                            // slot 5 0x00BFA920
    virtual bool Load(CDataInputStream&);                                                                                    // slot 8 0x00BFA0F0
    virtual LOCAL_DETAIL_PRIMITIVE_TYPE GetType() const;                                                                     // slot 9 0x00BDFBA0
    // the destructor is implicit (compiler-made in the PDBs)
public:   // members: size only
    unsigned char _body[0x40];
};
#endif
#endif
