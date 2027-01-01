namespace row_object {
struct Block { unsigned long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };
static int g_data_deleted; static void* g_last_data;
static void __fastcall DeleteData(void* data) { ++g_data_deleted; g_last_data = data; }
static void GiveBack(void** pointer)                                 // ~CCountedPointer: pointer[0] the data, pointer[1] the count block
{
    Block* block = (Block*)pointer[1];
    if (block && --block->RefCount == 0) { block->DeleteFunc(block->Data); operator delete(block); }
    pointer[0] = pointer[1] = 0;
}
// `object` is ready and holds the counted pointer at `pointer`. flags: 0 and 2 leave the memory alone, 1 and 3 give it back.
static bool EndIsRight(void* object, void** pointer, unsigned int flags, unsigned long references, int number)
{
    Block block = { references, DeleteData, &number };
    pointer[0] = references ? &number : 0; pointer[1] = references ? &block : 0;
    g_base_ended = g_freed = g_data_deleted = 0; g_last_freed = g_last_data = 0;
    if (EndBySlotZero(object, flags) != object) return Wrong("slot 0 does not return the object", number);
    if (references && block.RefCount != references - 1) return Wrong("the counted pointer was not given back", number);
    if (g_data_deleted != (references == 1) || (references == 1 && g_last_data != &number)) return Wrong("the data was not deleted once at the last reference", number);
    if (g_base_ended != 1) return Wrong("the base class was not ended once", number);
    if (g_freed != (int)(references == 1) + (int)(flags & 1) || ((flags & 1) && g_last_freed != object)) return Wrong("the wrong memory was given back", number);
    return true;
}
}
