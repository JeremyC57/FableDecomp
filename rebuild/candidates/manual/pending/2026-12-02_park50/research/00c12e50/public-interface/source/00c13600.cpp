// Leaf: ??_GCPooledResource@@QAEPAXI@Z
#include "libpk/CPooledResource.h"
namespace {
// VC7.1 emits the out-of-line scalar deleting destructor for the nonvirtual destructor.
void DeleteStreamRequest(CPooledResource* request)
{
    delete request;
}
}
