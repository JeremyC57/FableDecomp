#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_NAV_WIDTH_PASS30
#include "engine/C2DLineF.h"
#include <stdio.h>
int main()
{
    unsigned cases = 0;
    for (int x1 = -2; x1 <= 2; ++x1)
        for (int y1 = -2; y1 <= 2; ++y1)
            for (int x2 = -2; x2 <= 2; ++x2)
                for (int y2 = -2; y2 <= 2; ++y2) {
                    C2DLineF line;
                    line.Point1 = C2DVector(float(x1), float(y1));
                    line.Point2 = C2DVector(float(x2), float(y2));
                    for (int x = -3; x <= 3; ++x)
                        for (int y = -3; y <= 3; ++y)
                            for (int distance = -2; distance <= 2; ++distance) {
                                const int dx = 2 * x - x1 - x2, dy = 2 * y - y1 - y2;
                                const int sx = x1 - x2, sy = y1 - y2;
                                const bool expected = dx * dx + dy * dy < sx * sx + sy * sy + 4 * distance * distance;
                                if (line.IsWithinDist(C2DVector(float(x), float(y)), float(distance)) != expected)
                                    return 1;
                                ++cases;
                            }
                }
    printf("00a57a40_TEST PASS (%u distance comparisons)\n", cases);
    return 0;
}
