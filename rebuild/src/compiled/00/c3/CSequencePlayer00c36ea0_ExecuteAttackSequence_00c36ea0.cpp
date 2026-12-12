// CGridCursor::UpdateCell(long rebuild) -- (re)starts the cursor on the cell origin, then for every region snapshot entry offsets the origin's horizontal cell; when the world has a track for that cell, plays the track at the cell's position with Z = track height + track start for (end - start), and on a rebuild finishes the track at a flagged entry; then ends the walk
// Leaf: ?UpdateCell@CGridCursor@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C36EA0, length 265 bytes (`ret 4`; 8-aligned ebp frame for the packed
//          cell keys). Only caller CGridCursor::Update 0x00C372A5.
// Identity (descriptive, style): libpk has no PDB or RTTI. C32X s4ai: cursor, snapshot, key, world and track from the
//          shared libpk headers (was CSequencePlayer_00c36ea0::ExecuteAttackSequence, a propagated label).
// Callees: Restart 0x00C36DB0, Begin(&CellOrigin) 0x00C36E00, the snapshot (+0xc) count 0x00C463B0 / offset 0x00C463C0 /
//          flag 0x00C463E0, the origin's horizontal getter 0x00C25790 (hidden result), the __fastcall key builder
//          0x00C46E70 (out, origin, offset), the key's position getter 0x00C46EB0 (hidden result), the world's (+0) track
//          lookup 0x00C2A340 and track height 0x00C2A390 (float), the track's Play(position, duration) 0x00C36220 and
//          Finish(index) 0x00C36490, End 0x00C36E50.
// Shape: the horizontal origin and the position come from getters whose out-of-line result lands in a temporary that is
//          then copied into a named local (VC7.1 has no NRVO); the key is filled through an explicit out pointer (ecx) by
//          a __fastcall helper; the rebuild flag is a 32-bit argument re-read each pass.
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#include "libpk/CGridCursorOwners.h"

static C2DVector GetHorizontalCell(const CVector3& cell)
{
    C2DVector xy = cell.GetXY();
    return xy;
}

void CGridCursor::UpdateCell(long rebuild)
{
    if (rebuild)
        Restart();
    Begin(&CellOrigin);
    for (unsigned long i = 0; i < Cells->GetCount(); ++i) {
        C2DVector origin = GetHorizontalCell(CellOrigin);
        CGridCellKey key;
        AddCellOffset(&key, reinterpret_cast<const CGridCellKey&>(origin), Cells->GetCellOffset(i));
        CSequenceTrack* track = World->FindTrack(key);
        if (track) {
            C3DVector position = key.GetPosition();
            position.Z = World->GetTrackHeight(key) + track->Start;
            track->Play(position, track->End - track->Start);
            if (rebuild && Cells->GetCellFlag(i))
                track->Finish(i);
        }
    }
    End();
}
