// CSoundManagerLH::ExtractMetaData(const CWideString&, CBinaryFileDataWriter*) -- hands the file name and the writer to the sound system, when there is one
// Leaf: ?ExtractMetaData@CSoundManagerLH@@UAE_NABVCWideString@@PAVCBinaryFileDataWriter@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A3E800, length 37 bytes; slot 51 of the class table 0x0129D2C4.
#define FABLE_RETAIL_CSOUNDMANAGERLH_CLASS
#include "engine/CSoundManagerLH.h"

bool CSoundManagerLH::ExtractMetaData(const CWideString& fileName, CBinaryFileDataWriter* writer)
{
    if (SoundSystem)                                  // Fable.exe has no value for the other path: eax still holds the null pointer
        return SoundSystem->ExtractMetaData(fileName.GetAsCharArray(), *reinterpret_cast<LHA::CBinaryDataWriter*>(writer));
}
