// Behaviour test for 0x00C94AE0 _vp_couple(blobno, g, p, vi, res, mag_memo, mag_sort, ifloor, nonzero, sliding_lowpass) of psy.c, linked with the row object.
#include <cstdio>
#include <cmath>
// psy.c and codec_internal.h of libvorbis 1.0.1
#define P_NOISECURVES 3
struct vorbis_info_psy_global { int eighth_octave_lines; float preecho_thresh[7], postecho_thresh[7], stretch_penalty, preecho_minenergy, ampmax_att_per_sec;
    int coupling_pkHz[15], coupling_pointlimit[2][15], coupling_prepointamp[15], coupling_postpointamp[15], sliding_lowpass[2][15]; };
struct vorbis_look_psy { int n; struct vorbis_info_psy* vi; float*** tonecurves; float** noiseoffset; float* ath; long* octave; long* bark; long firstoc, shiftoc; int eighth_octave_lines, total_octave_lines; long rate; };
struct vorbis_info_mapping0 { int submaps, chmuxlist[256], floorsubmap[16], residuesubmap[16], coupling_steps, coupling_mag[256], coupling_ang[256]; };
struct vorbis_info_psy { int blockflag; float ath_adjatt, ath_maxatt, tone_masteratt[P_NOISECURVES], tone_centerboost, tone_decay, tone_abs_limit, toneatt[17];
    int noisemaskp; float noisemaxsupp, noisewindowlo, noisewindowhi; int noisewindowlomin, noisewindowhimin, noisewindowfixed; float noiseoff[P_NOISECURVES][17], noisecompand[40];
    float max_curve_dB; int normal_channel_p, normal_point_p, normal_start, normal_partition; double normal_thresh; };
static double __cdecl Floor(double x) { double i = (double)(long)x; return i > x ? i - 1.0 : i; }
extern "C" double (__cdecl* _imp__floor)(double) = Floor;                     // the import the row calls through
extern "C" void __fastcall _vp_couple(int blobno, vorbis_info_psy_global* g, vorbis_look_psy* p, vorbis_info_mapping0* vi, float** res, float** mag_memo, int** mag_sort, int** ifloor, int* nonzero, int sliding_lowpass);
static bool Near(double a, double b) { return fabs(a - b) < 1e-3; }

int main()
{
    static vorbis_info_psy psy; static vorbis_look_psy look; static vorbis_info_psy_global g; static vorbis_info_mapping0 map; int i;
    static float M[16], A[16], memo[8]; static int order[8] = { 0, 3, 2, 1, 6, 5, 4, 7 }, floorM[8], floorA[8]; float* res[2] = { A, M }; float* memos[1] = { memo }; int* orders[1] = { order }; int* floors[2] = { floorA, floorM }; int nonzero[2] = { 0, 0 };
    look.n = 8; look.vi = &psy; map.coupling_steps = 1; map.coupling_mag[0] = 1; map.coupling_ang[0] = 0;
    g.coupling_prepointamp[2] = 1; g.coupling_postpointamp[2] = 4; g.coupling_pointlimit[0][2] = 4;                  // 0.5 below line 4, 2.5 from there on
    for (i = 0; i < 16; ++i) M[i] = A[i] = 99.0f;
    _vp_couple(2, &g, &look, &map, res, memos, orders, floors, nonzero, 8);
    bool ok = nonzero[0] == 0 && nonzero[1] == 0 && M[8] == 99.0f && A[8] == 99.0f;                                   // two silent channels: nothing to do
    static const float m[8] = { 0.4f, 5.0f, 3.0f, 0.4f, 2.0f, -4.0f, 2.0f, 7.0f }, a[8] = { 0.3f, 3.0f, -5.0f, 2.0f, 1.0f, 1.0f, 2.0f, 7.0f }, qm[8] = { 1, 5, 3, 0, 1, -4, 1, 7 }, qa[8] = { 1, 3, -5, 2, 1, 1, 1, 7 };
    for (i = 0; i < 8; ++i) { M[i] = m[i]; A[i] = a[i]; M[8 + i] = qm[i]; A[8 + i] = qa[i]; memo[i] = 0.25f; floorM[i] = 255; floorA[i] = 255; }
    floorA[4] = 254; nonzero[1] = 1;
    _vp_couple(2, &g, &look, &map, res, memos, orders, floors, nonzero, 7);
    ok &= nonzero[0] == 1 && nonzero[1] == 1;                                                                        // the other channel counts now, too
    ok &= Near(M[8], 0.25 * 0.707107) && A[8] == 0.0f;                                                               // point: both below 0.5
    ok &= M[9] == 5.0f && A[9] == 2.0f;                                                                              // lossless: 5, 3 -> 5, 5 - 3
    ok &= M[10] == -5.0f && A[10] == -8.0f;                                                                          // 3, -5: the bigger is the magnitude
    ok &= M[11] == 2.0f && A[11] == -2.0f;
    ok &= Near(M[12], 0.25 * 0.729) && A[12] == 0.0f;                                                                // from the limit on: both below 2.5; the lower floors differ by one
    ok &= M[13] == -4.0f && A[13] == 5.0f;
    ok &= Near(M[14], 0.25 * 0.707107) && A[14] == 0.0f && M[15] == 0.0f && A[15] == 0.0f;                           // and nothing above the lowpass
    psy.normal_point_p = 1; psy.normal_partition = 4; psy.normal_thresh = 0.05;                                       // the energy of the points comes back as units, in the given order, but not below the limit
    for (i = 0; i < 8; ++i) { M[i] = A[i] = 0.1f; memo[i] = i == 6 ? -0.25f : 0.25f; floorA[i] = 255; } g.coupling_pointlimit[0][2] = 1;
    _vp_couple(2, &g, &look, &map, res, memos, orders, floors, nonzero, 8);
    for (i = 0; i < 8; ++i) ok &= Near(M[8 + i], i == 3 ? 1.0 : i == 6 ? -1.0 : 0.25 * 0.707107) && A[8 + i] == 0.0f;
    std::printf(ok ? "00c94ae0_TEST PASS\n" : "00c94ae0_TEST FAIL\n");
    return ok ? 0 : 1;
}
