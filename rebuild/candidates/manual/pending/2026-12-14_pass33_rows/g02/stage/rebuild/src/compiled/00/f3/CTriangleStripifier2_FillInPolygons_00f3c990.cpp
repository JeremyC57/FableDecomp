#define FABLE_RETAIL_STRIPIFIER_BOOL_FILL_CALL_PASS33
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_VECTOR_LONG_CLEAR_OWNER_PASS32
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26
// CTriangleStripifier2::FillInPolygons, BBBLibrary lib_triangle_stripifier2.obj.
// Leaf: ?FillInPolygons@CTriangleStripifier2@@AAEXABV?$CArray@G@@ABV?$CArray@V?$CArray@J@@@@0ABV?$CArray@_N@@AAV?$CArray@J@@AAV2@_N@Z
// Flags: /GS /Gr
#define FABLE_RETAIL_TRIANGLE_BOOL_INSERT
#define FABLE_RETAIL_TRIANGLE_BOOL_FILL
#define FABLE_RETAIL_VERTEX_BLOCK_BOOL_FILL_PASS30
#define FABLE_RETAIL_STLP_BOOL_VECTOR_SIZE_OWNERS_PASS26
#define FABLE_RETAIL_CBASECLASSNONCOPYABLE_ORIGINAL_ASSIGNMENT_RESULT_PASS22
#define FABLE_RETAIL_PASS22_SCOREBOARD_ORIGINAL_OVERFLOW_SCOPE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_PASS22_TRIANGLE_BEST_START
#define FABLE_RETAIL_PASS22_TRIANGLE_ORIGINAL_COMPLETE_DECLARATIONS
#include "engine/CTriangleStripifier2.h"
#include <limits.h>
#ifdef GAME_COMP_DEBUG
#include <assert.h>
#endif

void CTriangleStripifier2::FillInPolygons(
    const CArray<unsigned short>& poly_buffer, const CArray<CArray<long> >& vertex_to_poly_map,
    const CArray<unsigned short>& vertex_list, const CArray<bool>& poly_mask,
    CArray<long>& dest_poly_ids, CArray<unsigned short>& dest_polys, bool ignore_cache_checking)
{
    long poly_count = poly_buffer.size();
    long vertex_count = vertex_to_poly_map.size();
    dest_poly_ids.clear();
    dest_polys.clear();

    CArray<bool> polys_added(poly_count, false);
    CArray<bool> verts_cached(vertex_count, false);
    CArray<long> vert_to_list_pos(vertex_count, LONG_MIN);
    for (long vt = 0; vt < vertex_list.size(); ++vt)
        vert_to_list_pos[vertex_list[vt]] = vt;

    for (long vt = 0; vt < vertex_list.size(); ++vt) {
        long vert = vertex_list[vt];
        for (;;) {
            long best_poly = -1;
            long best_poly_score = LONG_MIN;
            for (long pl = 0; pl < vertex_to_poly_map[vert].size(); ++pl) {
                long poly = vertex_to_poly_map[vert][pl];
                if (poly_mask[poly] && !polys_added[poly]) {
                    long score = 0;
                    for (long i = 0; i < 3; ++i) {
                        long vert2 = poly_buffer[poly * 3 + i];
                        if (!verts_cached[vert2] && vert_to_list_pos[vert2] > vt)
                            goto next_polygon;
                    }
                    for (long i = 0; i < 3; ++i) {
                        long this_vert = poly_buffer[poly * 3 + i];
                        if (verts_cached[this_vert] || this_vert == vert)
                            ++score;
                    }
                    unsigned short new_vert_ids[3];
                    new_vert_ids[0] = poly_buffer[poly * 3];
                    new_vert_ids[1] = poly_buffer[poly * 3 + 1];
                    new_vert_ids[2] = poly_buffer[poly * 3 + 2];

                    long times_rotated = 0;
                    for (; times_rotated < 2; ++times_rotated) {
                        bool rotated = false;
                        for (long t1 = 2; t1 >= 1; --t1) {
                            for (long t2 = t1 - 1; t2 >= 0; --t2) {
                                long cache_order1 = vert_to_list_pos[new_vert_ids[t1]];
                                long cache_order2 = vert_to_list_pos[new_vert_ids[t2]];
                                if (!verts_cached[new_vert_ids[t2]] && !verts_cached[new_vert_ids[t1]]
                                    && cache_order2 > cache_order1) {
                                    unsigned short temp = new_vert_ids[2];
                                    new_vert_ids[2] = new_vert_ids[1];
                                    new_vert_ids[1] = new_vert_ids[0];
                                    new_vert_ids[0] = temp;
                                    rotated = true;
                                    break;
                                }
                            }
                            if (rotated)
                                break;
                        }
                        if (!rotated)
                            break;
                    }
                    if (times_rotated < 2)
                        score += 100;
                    if (score > best_poly_score) {
                        best_poly_score = score;
                        best_poly = poly;
                    }
                }
            next_polygon:
                continue;
            }
            if (best_poly >= 0) {
                unsigned short new_vert_ids[3];
                new_vert_ids[0] = poly_buffer[best_poly * 3];
                new_vert_ids[1] = poly_buffer[best_poly * 3 + 1];
                new_vert_ids[2] = poly_buffer[best_poly * 3 + 2];

                long times_rotated = 0;
                for (; times_rotated < 2; ++times_rotated) {
                    bool rotated = false;
                    for (long t1 = 2; t1 >= 1; --t1) {
                        for (long t2 = t1 - 1; t2 >= 0; --t2) {
                            long cache_order1 = vert_to_list_pos[new_vert_ids[t1]];
                            long cache_order2 = vert_to_list_pos[new_vert_ids[t2]];
                            if (!verts_cached[new_vert_ids[t2]] && !verts_cached[new_vert_ids[t1]]
                                && cache_order2 > cache_order1) {
                                unsigned short temp = new_vert_ids[2];
                                new_vert_ids[2] = new_vert_ids[1];
                                new_vert_ids[1] = new_vert_ids[0];
                                new_vert_ids[0] = temp;
                                rotated = true;
                                break;
                            }
                        }
                        if (rotated)
                            break;
                    }
                    if (!rotated)
                        break;
                }
                dest_poly_ids.push_back(best_poly);
                for (long i = 0; i < 3; ++i) {
                    dest_polys.push_back(new_vert_ids[i]);
                    if (!verts_cached[new_vert_ids[i]])
                        verts_cached[new_vert_ids[i]] = true;
                }
                polys_added[best_poly] = true;
            } else {
                break;
            }
        }
    }

#ifdef GAME_COMP_DEBUG
    if (!ignore_cache_checking) {
        CArray<bool> msk;
        long sec_poly_count = CalcSectionPolyMask(poly_buffer, vertex_to_poly_map, vertex_list, msk);
        assert(sec_poly_count > 0);
        assert(dest_poly_ids.size() == sec_poly_count);
        assert(dest_polys.size() == 3 * sec_poly_count);
    }
#endif
}
