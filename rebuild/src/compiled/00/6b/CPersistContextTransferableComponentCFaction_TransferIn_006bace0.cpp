// CPersistContext_TransferableComponent<CFaction>::TransferIn(CPersistContext& context, CStringParser& parser) -- parses the faction through a CPersistTraits<CFaction> whose DefaultVal is a default-constructed CFaction
// Leaf: ?TransferIn@?$CPersistContext_TransferableComponent@VCFaction@@@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006BACE0, 54 bytes, `ret 8`. PDB:
// ?TransferIn@?$CPersistContext_TransferableComponent@VCFaction@@@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z.
// Callees: 0x006BA420 CFaction::CFaction() (it builds Name and the two empty sets; manifest label
// `std::pair<CCharString,CCharString>::pair` is propagated), 0x006BA480 CPersistTraits<CFaction>::TransferIn,
// 0x006BA6D0 CFaction::~CFaction() (manifest label `~CPatchTesselationEdgeStrip` is propagated).
// Persist READ hook (vtable slot 1) of the component wrapper { vptr; T* Object; }. The traits object
// (PDB: { CFaction DefaultVal; }) fills the whole 0x1C-byte frame: CFaction = { CCharString Name; set<CCharString>
// AlliedFactions; set<CCharString> EnemyFactions; } is 36 bytes in Ego_r.pdb but 0x1C in retail (STLport sets are
// 12 bytes, PDB 16). The implicit traits constructor/destructor call the out-of-line CFaction ones; the module is
// built without C++ exceptions (no EH frame around the traits' lifetime).
// Class (account C, 2026-12-26): the shared engine/CPersistContext_TransferableComponent.h in place of a local copy; TransferOut and TransferIn are private there, as in the PDBs.
class CPersistContext;
class CStringParser;
class CCharString;
#define FABLE_RETAIL_CFACTION_CTOR_OUTOFLINE
#include "engine/CFaction.h"

template <class T> struct CPersistTraits {
    T DefaultVal;
    void TransferIn(CPersistContext& context, CStringParser& parser, T& value);   // 0x006BA480 for CFaction
};

#include "engine/CPersistContext_TransferableComponent.h"

template <class T>
void CPersistContext_TransferableComponent<T>::TransferIn(CPersistContext& context, CStringParser& parser)
{
    CPersistTraits<T> traits;
    traits.TransferIn(context, parser, *Object);
}

template void CPersistContext_TransferableComponent<CFaction>::TransferIn(CPersistContext& context, CStringParser& parser);