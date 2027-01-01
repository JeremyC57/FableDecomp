//T the fade of a cloth by its distance from the camera, CEngineClothSimulationMeshBase::CalculateFadeOut in the row's object, reads NEngineInternal::GPCamera: 0 up to the start, then rising to 1
#include <math.h>
extern "C" { char *g_camera, *g_simulation; }
//A 01436ea0 _g_camera
//A 01436e68 _g_simulation
extern "C" float __fastcall FadeOut(const void* cloth, void*, const float* position);
//X 00b806e0 FadeOut 12
int main()
{
    static char camera[0x60], simulation[0x1070]; g_camera = camera; g_simulation = simulation; float* eye = &At<float>(camera, 0x54); float* set = &At<float>(simulation, 0x1060); int zero = 0, one = 0, between = 0;
    for (int turn = 0; turn < 20000; ++turn) {
        float p[3]; for (int i = 0; i < 3; ++i) { eye[i] = (float)Random(200); p[i] = (float)Random(200); } set[0] = (float)(1 + Random(3)); set[1] = (float)(1 + Random(7)) / 8.0f; set[2] = (float)(20 + Random(100));        // scale, start as a part of the end, end
        double x = p[0] - eye[0], y = p[1] - eye[1], z = p[2] - eye[2]; float far_ = (float)sqrt(x * x + y * y + z * z), start = (float)((double)set[1] * set[2] * set[0]), got = FadeOut(0, 0, p);
        double want = far_ > start ? ((double)far_ - start) / ((double)set[2] * set[0] - start) : 0.0; if (far_ > start && !(want <= 1.0)) want = 1.0;
        CHECK(fabs(got - want) < 1e-5); zero += got == 0; one += got == 1; between += got > 0 && got < 1;
    }
    CHECK(zero > 1000 && one > 1000 && between > 1000);
