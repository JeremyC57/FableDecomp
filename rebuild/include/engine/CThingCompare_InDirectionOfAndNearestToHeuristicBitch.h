#ifndef FABLE_ENGINE_DIRECTION_NEAREST_COMPARATOR_H
#define FABLE_ENGINE_DIRECTION_NEAREST_COMPARATOR_H
// Retail opt-in (Codex pass 18): original anonymous-namespace class in both
// cover TUs; Ego_r/FableWin name sets and Pos/Dir type records establish this identity.
namespace {
class CThingCompare_InDirectionOfAndNearestToHeuristicBitch {
public:
    C2DVector Pos;                              // +0x00
    C2DVector Dir;                              // +0x08
    float GetWeightFromParams(float dot, float distance) const
    {
        return (float)pow(dot, (float)((long)distance / 4 * 2 + 1));
    }
    bool operator()(const CThing* a, const CThing* b) const;
#ifdef FABLE_RETAIL_CTHINGCOMPARE_INDIRECTIONOFANDNEARESTTOHEURISTICBITCH_CTOR
    // HP37 header-lane opt-in (drafted by HP36) (NF567 draft, F567-1, rows 0x00979260 / 0x0097AAE0 ProcessCoverThingList): FableWin.pdb
    // ??0CThingCompare_InDirectionOfAndNearestToHeuristicBitch@?A0x..@@QAE@ABVC3DVector@@0@Z (both cover TUs; inline in retail: the
    // callers build the comparator in place in the sort's argument area and normalise Dir, `add ecx,8 ; call 0x00A14540`).
    // Needs C3DVector complete and FABLE_RETAIL_C2DVECTOR_FROM3D + FABLE_RETAIL_C2DVECTOR_NORMALISE. No layout change.
    CThingCompare_InDirectionOfAndNearestToHeuristicBitch(const C3DVector& pos, const C3DVector& dir) : Pos(pos), Dir(dir) { Dir.Normalise(); }
#endif
};
}
#endif
