// C32X s4a: Codex pass 32 test; FABLE_TEST_LINK_SUBJECT makes it link the row object. The three value helpers the
// subject calls (landed separately at 0x00C25790, 0x00C46DC0 and 0x00C25730) get plain test doubles below.
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00c371c0.cpp"
#else
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#include "libpk/CGridCursor.h"
#endif

// Test doubles for the landed value helpers (horizontal components, two-float equality, three-float inequality).
C2DVector CVector3::GetXY() const { return C2DVector(Coordinates.X, Coordinates.Y); }
bool __fastcall operator==(const C2DVector& left, const C2DVector& right) { return left.X == right.X && left.Y == right.Y; }
bool __fastcall C3DVector::operator!=(const C3DVector& other) const { return X != other.X || Y != other.Y || Z != other.Z; }

// The cursor fixture directly invokes the subject. The real collection is not queried here.
void CGridCursorItems::Slot0() {}
void CGridCursorItems::Slot1() {}
void CGridCursorItems::Slot2() {}
void CGridCursorItems::Slot3() {}
void CGridCursorItems::Slot4() {}
void CGridCursorItems::Slot5() {}
void CGridCursorItems::Slot6() {}
void CGridCursorItems::Slot7() {}
void CGridCursorItems::Slot8() {}
void CGridCursorItems::Slot9() {}
void CGridCursorItems::ForEach(CGridCursorVisitor*) {}

static CVector3 nextCell, nextFraction, received;
static unsigned long trace, rebuilt, checks, errors;
static bool removeCells;
static void check(bool value) { ++checks; if (!value) ++errors; }
static void mark(unsigned int call) { trace = trace * 10 + call; }
static void set(CVector3& vector, float x, float y, float z) {
    vector.Coordinates.X = x; vector.Coordinates.Y = y; vector.Coordinates.Z = z;
}
static bool same(const CVector3& left, const CVector3& right) {
    return memcmp(&left.Coordinates, &right.Coordinates, 12) == 0;
}
void CGridCursor::UpdateRadius() {
    mark(1);
    check(!RadiusDirty);
    if (removeCells) Cells = 0;
}
CVector3 CGridCursor::GetCell(CVector3* fraction) const {
    mark(2);
    check(fraction->Coordinates.X == 0 && fraction->Coordinates.Y == 0 && fraction->Coordinates.Z == 0);
    *fraction = nextFraction;
    return nextCell;
}
void CGridCursor::UpdateCell(long rebuild) {
    mark(3); check(same(CellOrigin, nextCell)); rebuilt = rebuild;
}
void CGridCursor::PostFraction(CVector3* fraction) { mark(4); received = *fraction; }

int main() {
    int cases = 0;
    for (unsigned int i = 0; i < 4096; ++i) {
        CGridCursor cursor;
        CGridCursorWorld world;
        bool dirty = (i & 1) != 0, configured = (i & 2) != 0;
        world.Disabled = (i & 4) != 0;
        long force = (i & 8) ? ((i & 1024) ? -1 : 7) : 0;
        bool moveX = (i & 16) != 0, moveY = (i & 32) != 0, moveZ = (i & 64) != 0;
        removeCells = (i & 128) != 0;
        float base = (i >> 8) * 0.5f;
        cursor.World = &world;
        cursor.Cells = configured ? reinterpret_cast<CRegionSnapshot*>(&cursor) : 0;
        cursor.RadiusDirty = dirty;
        set(cursor.CellOrigin, base, -base, base);
        CVector3 original = cursor.CellOrigin;
        set(nextCell, base + (moveX ? 2 : 0), -base + (moveY ? 3 : 0), base - (moveZ ? 4 : 0));
        set(nextFraction, base + 0.125f, base + 0.25f, base - 0.5f);
        set(received, 71, 72, 73);
        trace = rebuilt = 0;
        cursor.Update(force);
        bool active = configured && !(dirty && removeCells);
        bool changed = active && !world.Disabled && (force || moveX || moveY || moveZ);
        unsigned long want = dirty ? 12 : 2;
        if (changed) want = want * 10 + 3;
        if (active) want = want * 10 + 4;
        check(trace == want);
        check(!cursor.RadiusDirty);
        check(rebuilt == (unsigned int)(changed && (force || moveX || moveY)));
        check(same(cursor.CellOrigin, changed ? nextCell : original));
        if (active) check(same(received, nextFraction));
        ++cases;
    }
    if (errors) { printf("FAIL %lu / %lu\n",errors,checks); return 1; }
    printf("00c371c0_TEST PASS %d cases, %lu checks\n",cases,checks);
    return 0;
}