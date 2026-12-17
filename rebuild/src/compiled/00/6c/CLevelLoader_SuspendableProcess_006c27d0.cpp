// CLevelLoader::SuspendableProcess(): the loader's CASuspendableProcess slot 4 override (retail RTTI); tail-jumps to the queue step 0x006C2710.
// Leaf: ?SuspendableProcess@CLevelLoader@@MAEXXZ
// Naming (PLAN5 agent A, E3): was an extern "C" stand-in (_CLevelLoader_SuspendableProcess) jumping to _ForwardTarget_006c2710; now the
// protected virtual member declared in engine/CLevelLoader.h behind FABLE_RETAIL_CLEVELLOADER_SUSPENDABLEPROCESS, calling the target under
// its landed name ?ProcessHoverAnimQueue@CLevelLoader@@QAEXXZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELLOADER
#define FABLE_RETAIL_CLEVELLOADER_SUSPENDABLEPROCESS
#include "fable_string.h"
#include "engine/CLevelLoader.h"

void CLevelLoader::SuspendableProcess()
{
    ProcessHoverAnimQueue();
}
