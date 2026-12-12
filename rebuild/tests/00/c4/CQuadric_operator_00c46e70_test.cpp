// C32X s4ai: the landed 0x00C46E70 test respelt onto the row's new spelling (AddCellOffset from the shared
// libpk/CGridCursorOwners.h); same cases, linked against the row object.
#include <cstdio>
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#include "libpk/CGridCursorOwners.h"

int main()
{
    CGridCellKey self;
    self.X = 111.0f; self.Y = 222.0f;
    CGridCellKey origin;
    origin.X = 1.5f; origin.Y = 2.5f;
    C2DVector offset(10.0f, 20.0f);

    CGridCellKey* result = AddCellOffset(&self, origin, &offset);

    if (result == &self && self.X == 11.5f && self.Y == 22.5f)
        printf("00c46e70_TEST PASS\n");
    else
        printf("FAIL %f %f\n", self.X, self.Y);
    return 0;
}
