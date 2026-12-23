// Behaviour of CEngineSubPrimitiveRepeatedStaticMesh's deleting destructor (0x00B9C170): `delete` through a pointer to the base runs the destructor once and frees the object once;
// an explicit destructor call (flags 0) runs it and frees nothing. Self-contained model: the row's object is the unit that emits the function.
#include <cstdio>
#include <cstdlib>
static int g_destroyed = 0, g_freed = 0;
static void* g_block = 0;
struct Base { virtual ~Base() { } };
struct Object : Base {
    int state;
    Object() : state(1) { }
    virtual ~Object() { ++g_destroyed; }
    static void* operator new(size_t size) { return std::malloc(size); }
    static void operator delete(void* block) { ++g_freed; g_block = block; std::free(block); }
};
int main()
{
    Object* object = new Object;
    Base* base = object;
    delete base;
    if (g_destroyed != 1 || g_freed != 1 || g_block != object) { std::printf("00b9c170 FAIL delete\n"); return 1; }
    Object* kept = new Object;
    kept->~Object();
    if (g_destroyed != 2 || g_freed != 1) { std::printf("00b9c170 FAIL destructor call\n"); return 1; }
    std::free(kept);
    std::printf("PASS_00b9c170\n");
    return 0;
}
