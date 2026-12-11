// Behaviour test for 0x004FAB10 C2DBoxI::ContainsPoint(const C2DCoordI&) const (C32X, run y1). It replaces the landed test, which called a
// local model through inline assembly. This test declares the member out of line (FABLE_RETAIL_UPDATE_NEAREST_INTERESTING) and links the
// row object, which emits the shared in-class body as its pick-any COMDAT. Every point of a grid around a set of boxes (including empty and
// inverted boxes and the extreme long values) is checked against the rule: lower bounds included, upper bounds excluded, on both axes.
#define FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
#include "engine/C2DBoxI.h"
#include <stdio.h>
#include <limits.h>

static bool expected(const C2DBoxI& box, long x, long y)
{
    return x >= box.TLX && x < box.BRX && y >= box.TLY && y < box.BRY;
}

int main()
{
    static const long boxes[][4] = {
        {10, 20, 30, 40}, {-5, -7, 5, 7}, {0, 0, 0, 0}, {3, 3, 4, 4}, {8, 2, 2, 8},
        {LONG_MIN, LONG_MIN, LONG_MAX, LONG_MAX}, {-1, LONG_MIN, 1, -LONG_MAX}};
    static const long extra[] = {LONG_MIN, LONG_MIN + 1, -LONG_MAX, LONG_MAX - 1, LONG_MAX};
    unsigned long cases = 0;
    for (unsigned b = 0; b < sizeof(boxes) / sizeof(boxes[0]); ++b) {
        C2DBoxI box;
        box.TLX = boxes[b][0]; box.TLY = boxes[b][1]; box.BRX = boxes[b][2]; box.BRY = boxes[b][3];
        long xs[64], ys[64]; unsigned nx = 0, ny = 0;
        for (long d = -2; d <= 2; ++d) {
            xs[nx++] = box.TLX + d; xs[nx++] = box.BRX + d; ys[ny++] = box.TLY + d; ys[ny++] = box.BRY + d;
        }
        for (unsigned e = 0; e < sizeof(extra) / sizeof(extra[0]); ++e) { xs[nx++] = extra[e]; ys[ny++] = extra[e]; }
        for (unsigned i = 0; i < nx; ++i)
            for (unsigned j = 0; j < ny; ++j) {
                C2DCoordI p; p.X = xs[i]; p.Y = ys[j];
                if (box.ContainsPoint(p) != expected(box, p.X, p.Y)) {
                    printf("BAD box %u x %ld y %ld\n", b, p.X, p.Y);
                    return 1;
                }
                ++cases;
            }
    }
    printf("%lu cases\nOK_0x004fab10\n", cases);
    return 0;
}
