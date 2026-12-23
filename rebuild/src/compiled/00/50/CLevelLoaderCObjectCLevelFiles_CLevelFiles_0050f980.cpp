// CLevelLoader::CObject::CLevelFiles::~CLevelFiles() -- release the three counted file pointers in reverse declaration order
// Leaf: ??1CLevelFiles@CObject@CLevelLoader@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0050F980, 129 bytes. Callees: the DeleteData stored in each count block, operator delete 0x00BFE9BC. The implicit destructor (both PDB name sets).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELLOADER
#define FABLE_RETAIL_CLEVELFILES_IMPLICIT
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CLevelLoader.h"

// Fidelity: scaffolding, not retail: the class declares no destructor; the qualified call in this helper makes VC7.1 emit the implicit destructor
// as a pick-any COMDAT. Nothing calls the helper.
namespace {
void DestroyCLevelFiles(CLevelLoader::CObject::CLevelFiles* files)
{
    files->CLevelLoader::CObject::CLevelFiles::~CLevelFiles();
}
}
