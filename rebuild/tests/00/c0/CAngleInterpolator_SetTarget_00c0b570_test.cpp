// Test for 0x00C0B570 CRampedParam::SetTarget(float, float, float) (C32X port of the Codex test).
// FABLE_TEST_LINK_SUBJECT: the row is linked, not compiled here; SetTarget is declared by the shared libpk/CFader.h. Out-of-line callees
// are fixtures under their retail names: CRampedParam::SetImmediate 0x00C0B510 (records the snap and does it), WrapAngle 0x00C0B4C0
// (the landed wrap into [-pi, pi)) and InvertMatrix3x4 0x00C1D1C0 (an exact cofactor inverse of the 3x3 part, zero translation; it
// records each call). The expected Taylor coefficients are the Cramer solution of the ramp system in double, as in Codex's test.
// Update / CInterpolatedFloat are not this row and are not called.
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <math.h>
#include <string.h>
#define FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT_LTR
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "engine/C3DVector.h"
#include "engine/CMatrix3x4.h"
#include "libpk/CFader.h"

static unsigned long checks, errors, caseNo, snaps, inversions;
static float snapValue;
static void checkAt(bool ok, int line)
{
    ++checks;
    if (!ok) { if (errors < 5) printf("case %lu line %d\n", caseNo, line); ++errors; }
}
#define CHECK(x) checkAt((x), __LINE__)
static bool close(double actual, double expected) { return fabs(actual - expected) <= 2.0e-4 * (1.0 + fabs(expected)); }

float FABLE_STDCALL WrapAngle(float x)
{
    const float pi = 3.14159265f;
    if (x >= pi) return x - 2 * pi;
    if (x < -pi) return x + 2 * pi;
    return x;
}
void CRampedParam::SetImmediate(float value)
{
    ++snaps; snapValue = value;
    if (m_bAngle) value = WrapAngle(value);
    m_value = m_target = value;
    m_targetRate = m_rate = m_10 = m_time = m_duration = 0.0f;
    for (int i = 0; i < 5; ++i) m_coef[i] = 0.0f;
}
void FABLE_FASTCALL InvertMatrix3x4(CMatrix3x4* out, const CMatrix3x4& m)
{
    ++inversions;
    CHECK(m.E41 == 0 && m.E42 == 0 && m.E43 == 0);
    const double a[3][3] = { { m.E11, m.E12, m.E13 }, { m.E21, m.E22, m.E23 }, { m.E31, m.E32, m.E33 } };
    const double det = a[0][0] * (a[1][1] * a[2][2] - a[1][2] * a[2][1]) - a[0][1] * (a[1][0] * a[2][2] - a[1][2] * a[2][0])
                     + a[0][2] * (a[1][0] * a[2][1] - a[1][1] * a[2][0]);
    double inv[3][3];
    for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) {
        const int r0 = (j + 1) % 3, r1 = (j + 2) % 3, c0 = (i + 1) % 3, c1 = (i + 2) % 3;
        inv[i][j] = (a[r0][c0] * a[r1][c1] - a[r0][c1] * a[r1][c0]) / det;
    }
    out->E11 = (float)inv[0][0]; out->E12 = (float)inv[0][1]; out->E13 = (float)inv[0][2];
    out->E21 = (float)inv[1][0]; out->E22 = (float)inv[1][1]; out->E23 = (float)inv[1][2];
    out->E31 = (float)inv[2][0]; out->E32 = (float)inv[2][1]; out->E33 = (float)inv[2][2];
    out->E41 = out->E42 = out->E43 = 0.0f;
}
static double determinant(const double a[3][3])
{
    return a[0][0] * (a[1][1] * a[2][2] - a[1][2] * a[2][1]) - a[0][1] * (a[1][0] * a[2][2] - a[1][2] * a[2][0])
         + a[0][2] * (a[1][0] * a[2][1] - a[1][1] * a[2][0]);
}
static void checkRamp(const CRampedParam& p, float start, float speed, float target, float rate, float t)
{
    const double h = t * t * 0.5, c = (t * h) / 3.0, q = (h * h) / 6.0;
    const double matrix[3][3] = { { q, c, h }, { c, h, t }, { h, t, 1 } };
    const double right[3] = { double(target) - start - double(speed) * t, rate - speed, 0 };
    const double det = determinant(matrix);
    for (int j = 0; j < 3; ++j) {
        double replaced[3][3];
        memcpy(replaced, matrix, sizeof(matrix));
        for (int i = 0; i < 3; ++i) replaced[i][j] = right[i];
        CHECK(close(p.m_coef[4 - j], determinant(replaced) / det));
    }
}
int main()
{
    const float durations[] = { -3.0f, 0.0f, 0.000999f, 0.001f, 0.015625f, 0.25f, 1, 2, 8, 64 };
    const float angles[] = { -7.5f, -3.14159265f, -1.25f, 0, 1.25f, 3.14159265f, 7.5f };
    for (int i = 0; i < 10; ++i) for (int j = 0; j < 7; ++j) for (int k = 0; k < 7; ++k)
    for (int mode = 0; mode < 2; ++mode) for (int speedIndex = 0; speedIndex < 3; ++speedIndex) {
        const float t = durations[i], start = angles[j], target = angles[k];
        const float rate = speedIndex - 1.25f, speed = (speedIndex - 1) * 0.75f;
        CRampedParam p;
        memset(&p, 0x44, sizeof(p));
        p.m_bAngle = mode != 0; p.m_value = start; p.m_rate = speed; p.m_10 = 19.25f;
        const float wanted = mode ? WrapAngle(target) : target;
        float origin = start;
        if (mode) {
            const float distance = wanted - start;
            if (distance >= 3.14159265f) origin += 6.28318531f;
            else if (distance < -3.14159265f) origin -= 6.28318531f;
        }
        snaps = inversions = 0;
        p.CRampedParam::SetTarget(target, rate, t);
        CHECK(p.m_bAngle == (mode != 0));
        if (t < 0.001f) {
            CHECK(snaps == 1 && snapValue == target && inversions == 0);
            CHECK(close(p.m_value, wanted) && p.m_target == p.m_value && p.m_10 == 0 && p.m_duration == 0);
        } else {
            CHECK(snaps == 0 && inversions == 1);
            CHECK(close(p.m_target, wanted));
            CHECK(close(p.m_value, origin) && close(p.m_coef[0], origin));
            CHECK(p.m_rate == speed && p.m_coef[1] == speed && p.m_targetRate == rate && p.m_duration == t && p.m_time == 0 && p.m_10 == 19.25f);
            checkRamp(p, origin, speed, wanted, rate, t);
        }
        ++caseNo;
    }
    printf("%lu ramp paths, %lu checks, %lu failures\n", caseNo, checks, errors);
    if (!errors) printf("00c0b570_TEST PASS\n");
    return errors != 0;
}