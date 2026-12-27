// CSalOutputOpenAL::Create(device, window, multithreaded) -- slot 1: loads the OpenAL library when it is not loaded yet; true when it is there
// Leaf: ?Create@CSalOutputOpenAL@@UAE_NPBU_GUID@@PAUHWND__@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C57460, 37 bytes (+ int3 padding), thiscall `ret 0Ch` (the three arguments
// Name: descriptive: neither the SDK nor a PDB has the class (engine/CSalOutputOpenAL.h); the method name is that of slot 1 of CSalOutput.
// Naming (kit C_SALTABS_1): the self was ?Initialize@CVtable_012b8ed4@@UAE_NPBXPAX_N@Z.
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALOPENAL_LOAD_DLL
#include "engine/CSalOpenAL.h"
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CSalOutputOpenAL.h"

bool CSalOutputOpenAL::Create(const GUID* device, HWND window, bool multithreaded)
{
    if (!g_OpenAL.IsLoaded())
        g_OpenAL.LoadDLL(false);
    return g_OpenAL.IsLoaded();
}
