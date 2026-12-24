// Behaviour test for 0x00456903 CPersistContext::Transfer<C3DVector>(C3DVector&): the empty key goes to CheckCRC in every mode, a binary load copies what
// the load stream returns into the value, a binary save hands the value to the save stream, the other modes leave it alone.
#include <cstdio>

struct C3DVector { float X, Y, Z; };
struct CMemoryDataInputStream { C3DVector Stored; C3DVector Read3DVector() { return Stored; } };
struct CDataOutputStream { const C3DVector* Written; int Count; void Write3DVector(const C3DVector& value) { Written = &value; ++Count; } };

class CPersistContext {
public:
    enum EMode { MODE_LOAD_TEXT = 0, MODE_SAVE_TEXT = 1, MODE_LOAD_BINARY = 2, MODE_SAVE_BINARY = 3, MODE_CLEAR = 4 };
    EMode Mode; CMemoryDataInputStream* PLoadStream; CDataOutputStream* PSaveStream;
    int Checks; bool EmptyKey;
    void CheckCRC(const char* name) { ++Checks; EmptyKey = EmptyKey && name[0] == 0; }
    template <class T> void Transfer(T& value);
};

template <> void CPersistContext::Transfer<C3DVector>(C3DVector& value)
{
    CheckCRC("");
    switch (Mode) {
    case MODE_LOAD_BINARY:
        value = PLoadStream->Read3DVector();
        break;
    case MODE_SAVE_BINARY:
        PSaveStream->Write3DVector(value);
        break;
    }
}

// The printed text is the catalog's pass pattern for this row; it still has the name the row was landed under.
static int Fail(const char* what) { std::printf("CEngineLightingManager_00456903_TEST FAIL %s\n", what); return 1; }

int main()
{
    CMemoryDataInputStream load = { { 11.0f, 22.0f, 33.0f } };
    CDataOutputStream save = { 0, 0 };
    CPersistContext context;
    context.PLoadStream = &load; context.PSaveStream = &save; context.Checks = 0; context.EmptyKey = true;

    C3DVector value = { -1.0f, -1.0f, -1.0f };
    context.Mode = CPersistContext::MODE_LOAD_BINARY;
    context.Transfer(value);
    if (value.X != 11.0f || value.Y != 22.0f || value.Z != 33.0f) return Fail("load");
    if (save.Count != 0) return Fail("load writes");

    context.Mode = CPersistContext::MODE_SAVE_BINARY;
    context.Transfer(value);
    if (save.Count != 1 || save.Written != &value) return Fail("save");

    C3DVector kept = { -1.0f, -1.0f, -1.0f };
    context.Mode = CPersistContext::MODE_CLEAR;
    context.Transfer(kept);
    if (kept.X != -1.0f || kept.Y != -1.0f || kept.Z != -1.0f || save.Count != 1) return Fail("other mode");

    if (context.Checks != 3 || !context.EmptyKey) return Fail("key");
    std::printf("CEngineLightingManager_00456903_TEST PASS\n");
    return 0;
}
