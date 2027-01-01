namespace row_object { struct Resource { void** VTable; long RefCount; int Deleted; }; static void __fastcall ResourceDelete(Resource* self) { ++self->Deleted; } }
extern "C" void __fastcall RowStateEnded(void** self)                // C3DAnimationBlendState::~C3DAnimationBlendState 0x004C2DF0
{
    row_object::Resource* r = (row_object::Resource*)self[1];
    if (r) { if (--r->RefCount == 0) ((void (__fastcall*)(void*))r->VTable[1])(r); self[1] = 0; }
    RowBaseEnded(self);
}
extern "C" void __fastcall RowInterpolatorEnded(void** self) { RowStateEnded(self + 3); RowStateEnded(self + 1); RowBaseEnded(self); }   // C3DAnimationInterpolator::~C3DAnimationInterpolator 0x004C2E90
#pragma comment(linker, "/alternatename:??1C3DAnimationBlendState@@UAE@XZ=@RowStateEnded@4")
#pragma comment(linker, "/alternatename:??1C3DAnimationInterpolator@@UAE@XZ=@RowInterpolatorEnded@4")
struct RowColour { unsigned char B, G, R, A; };
extern "C" void* __fastcall RowConstructor(void* self, int, unsigned __int64 unused, unsigned long mesh, const void* state, const float* box, const float* sphere, const void* orientation, int interpolation, unsigned char alpha, RowColour tint);
#pragma comment(linker, "/alternatename:@RowConstructor@48=??0CEnginePrimitive2DAnimatingMesh@@QAE@_KKABVC3DAnimationBlendState@@ABVC2DBoxF@@ABVC3DBoundingSphere@@ABVC3DOrientationInterpolator@@W4EEngineInterpolationSet@@EVCRGBColour@@@Z")
namespace row_object {
static bool RowIsRight()
{
    static void* table[2]; table[0] = 0; table[1] = (void*)&ResourceDelete;
    static const int places[4] = { 0x58, 0x5C, 0x64, 0x24 };         // the interpolator, its start state, its end state; the orientation has no animation
    for (int i = 0; i < 4 * 4 * 3; ++i) {
        int which = i % 4, flags = i / 4 % 4, references = i / 16;   // references besides those of the new object; 0: no animation at all
        unsigned char memory[0x90]; memset(memory, 0xCD, sizeof memory); Resource r = { table, references, 0 };
        void* state[2] = { 0, references ? &r : 0 }; float box[4] = { 1, 2, 3, 4 }, sphere[4] = { 5, 6, 7, 8 }, orientation[13]; RowColour tint = { 10, 20, 30, 40 };
        for (int k = 0; k < 13; ++k) orientation[k] = (float)(100 + k);
        g_base_made = 0;
        if (RowConstructor(memory, 0, 0, 77, state, box, sphere, orientation, 3, 0x80, tint) != memory || g_base_made != 1) return Wrong("the constructor", i);
        if (*(long*)memory != 0x25 || *(long*)(memory + 4) != 3 || memory[8] || memory[9] || memory[10] || memcmp(memory + 0x0C, box, 16) || *(long*)(memory + 0x1C) != 77 || memory[0x20] != 0x80) return Wrong("the first members", i);
        if (memcmp(memory + 0x28, orientation + 1, 48) || memcmp(memory + 0x6C, sphere, 16) || memcmp(memory + 0x7C, &tint, 4) || *(void**)(memory + 0x60) != state[1] || *(void**)(memory + 0x68) != state[1]) return Wrong("the other members", i);
        if (references && r.RefCount != references + 2) return Wrong("the new references", i);
        if (references == 1) r.RefCount = which == 0 ? 2 : 1;             // the object ends the last ones
        long before = r.RefCount; int ended = which == 0 ? 2 : which == 3 ? 0 : 1; g_base_ended = g_freed = 0; g_last_freed = 0; void* object = memory + places[which];
        if (EndBySlotZero(object, flags) != object) return Wrong("slot 0 does not return the object", i);
        if (references && r.RefCount != before - ended) return Wrong("the animation was not given back", i);
        if (r.Deleted != (references == 1 && which != 3)) return Wrong("the animation was not deleted once at the last reference", i);
        if (g_base_ended != (which ? 1 : 3)) return Wrong("the base classes were not ended once each", i);
        if (g_freed != (flags & 1) || (g_freed && g_last_freed != object)) return Wrong("the wrong memory was given back", i);
    }
    return true;
}
}
