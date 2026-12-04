// Leaf: ?GetData@CGameEventDataPackage@@QAEXJPAX@Z
#define FABLE_RETAIL_CGAMEEVENTDATAPACKAGE
#include "engine/CGameEventDataPackage.h"
#include <string.h>

void CGameEventDataPackage::GetData(long no_bytes, void* area)
{
    unsigned long read_pos = StartPos;
    unsigned char* byte_pointer = static_cast<unsigned char*>(area);
    long bytes_to_read;
    if (read_pos + no_bytes > sizeof(Data)) {
        bytes_to_read = sizeof(Data) - read_pos;
        __int64 overflow_check = read_pos + bytes_to_read;
        if (overflow_check < 0 || overflow_check > 0x7fffffff)
            return;
        memcpy(byte_pointer, &Data[read_pos], bytes_to_read);
        byte_pointer += bytes_to_read;
        read_pos = 0;
        bytes_to_read = no_bytes - bytes_to_read;
        memcpy(byte_pointer, &Data[read_pos], bytes_to_read);
        read_pos += bytes_to_read;
    } else {
        bytes_to_read = no_bytes;
        memcpy(byte_pointer, &Data[read_pos], bytes_to_read);
        read_pos = (read_pos + bytes_to_read) % sizeof(Data);
    }
    StartPos = read_pos;
    Length -= no_bytes;
}