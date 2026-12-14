// behaviour test for 0x00878A50 NCameraModes::CProjectileWeapon::StatRegisterMode: it clears the private static InvertY switch, every
// time, and touches nothing else.
#include <stdio.h>
#include "../src/compiled/00/87/CameraState_ResetCameraInputFlag_00878a50.cpp"

bool NCameraModes::CProjectileWeapon::InvertY;
// InvertY is private: an explicit instantiation names its address (access is not checked there, C++03 14.7.2/8).
static bool* g_InvertY;
template<bool* P> struct BindInvertY { BindInvertY() { g_InvertY = P; } static BindInvertY instance; };
template<bool* P> BindInvertY<P> BindInvertY<P>::instance;
template struct BindInvertY<&NCameraModes::CProjectileWeapon::InvertY>;

int main()
{
    int ok = g_InvertY != 0;
    if (ok) {
        *g_InvertY = true;  NCameraModes::CProjectileWeapon::StatRegisterMode(); ok = ok && !*g_InvertY;
        NCameraModes::CProjectileWeapon::StatRegisterMode(); ok = ok && !*g_InvertY;
        *g_InvertY = true;  NCameraModes::CProjectileWeapon::StatRegisterMode(); ok = ok && !*g_InvertY;
    }
    puts(ok ? "00878a50_TEST PASS" : "00878a50_TEST FAIL");
    return ok ? 0 : 1;
}
