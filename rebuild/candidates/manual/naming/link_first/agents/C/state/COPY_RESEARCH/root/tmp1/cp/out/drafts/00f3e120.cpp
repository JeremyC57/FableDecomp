#define FABLE_RETAIL_STRIPIFIER_BOOL_FILL_CALL_PASS33
#define FABLE_RETAIL_VERTEX_BLOCK_BOOL_FILL_PASS30
#define FABLE_RETAIL_TRIANGLE_BOOL_INSERT
#define FABLE_RETAIL_TRIANGLE_BOOL_FILL
#define FABLE_RETAIL_STLP_BOOL_VECTOR_SIZE_OWNERS_PASS26
// Leaf: ?FindBestStartVertex@CTriangleStripifier2@@AAEJABV?$CArray@G@@ABV?$CArray@V?$CArray@J@@@@ABV?$CArray@V?$CArray@G@@@@@Z
// Flags: /Gr /d2inlT70
// Retail: 0x00F3E120, 1411 bytes.
// Copies (2026-12-28): only the two callee bodies the compiler must have seen are kept, BuildRings 0x00F3D980 and BuildCacheOptimizedVertexList 0x00F3BA70
//   (declared only, the function is 1414 bytes); both copies equal their rows. The whole compiland text wrote 16 wrong copies. The bool storage
//   constructor 0x00451583 is the size-built text of FABLE_RETAIL_VERTEX_BLOCK_BOOL_FILL_PASS30, called out of line (.._BOOL_FILL_CALL_PASS33).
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
#include "fable_compiler.h"
#include "engine/CTriangleStripifier2.h"

static const float MAX_SECTION_SCORE = 1.0e30f;

#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "fable_assert.h"
#define FABLE_RETAIL_C3DTRIANGLE2_SETVERTEXINDEX
#include "engine/C3DTriangle2.h"

void CTriangleStripifier2::BuildRings(long start_vert,
    const CArray<unsigned short>& poly_buffer,
    const CArray<CArray<long> >& vertex_to_poly_map,
    const CArray<CArray<unsigned short> >& vertex_link_map,
    CArray<unsigned short>& vertex_to_ring_map,
    CArray<unsigned short>& vertex_to_ring_pos_map,
    CArray<CArray<unsigned short> >& rings)
{
    long vertex_count = vertex_to_poly_map.size();
    CArray<long> vertex_to_prev_ring_vert_map(vertex_count, -1L);
    vertex_to_ring_map.clear();
    vertex_to_ring_map.resize(vertex_count, (unsigned short)0xffff);
    vertex_to_ring_pos_map.clear();
    vertex_to_ring_pos_map.resize(vertex_count, (unsigned short)0xffff);
    rings.clear();
    CArray<unsigned short> prev_ring_list;
    prev_ring_list.push_back(start_vert);
    vertex_to_ring_map[start_vert] = 0;
    vertex_to_ring_pos_map[start_vert] = 0;
    rings.push_back(prev_ring_list);
    long ring_id = 1;
    while (prev_ring_list.size() > 0) {
        if (ring_id == 0xffff)
            break;
        CArray<unsigned short> ring_list;
        for (long pv = 0; pv < prev_ring_list.size(); ++pv) {
            long prev_ring_vert = prev_ring_list[pv];
            for (long cv = 0; cv < vertex_link_map[prev_ring_vert].size(); ++cv) {
                long new_vert = vertex_link_map[prev_ring_vert][cv];
                if (vertex_to_ring_map[new_vert] == 0xffff) {
                    vertex_to_ring_map[new_vert] = ring_id;
                    vertex_to_prev_ring_vert_map[new_vert] = prev_ring_vert;
                    ring_list.push_back(new_vert);
                }
            }
        }
        if (ring_list.size() == 0)
            break;
        CArray<unsigned short> ordered_ring_list;
        CArray<bool> verts_in_ordered_list(vertex_count);
        long current_vert = ring_list[0];
        long prev_ring_vert_pos = 0;
        while (true) {
            bool start_searching = true;
            long verts_searched = 0;
            long current_prev_ring_link = rings[ring_id-1][prev_ring_vert_pos];
            while (start_searching) {
                start_searching = false;
                for (long pl = 0; pl < vertex_to_poly_map[current_vert].size(); ++pl) {
                    long poly = vertex_to_poly_map[current_vert][pl];
                    long id = 0;
                    for (; id < 3; ++id)
                        if (poly_buffer[poly*3+id] == current_vert)
                            break;
                    long id1 = (id+1)%3;
                    long id2 = (id1+1)%3;
                    if (poly_buffer[poly*3+id1] == current_prev_ring_link) {
                        long fvert = poly_buffer[poly*3+id2];
                        if (vertex_to_ring_map[fvert] == ring_id && !verts_in_ordered_list[fvert]) {
                            current_vert = fvert;
                            ++verts_searched;
                            if (verts_searched <= ring_list.size())
                                start_searching = true;
                        }
                        break;
                    }
                }
            }
            vertex_to_ring_pos_map[current_vert] = ordered_ring_list.size();
            ordered_ring_list.push_back(current_vert);
            verts_in_ordered_list[current_vert] = true;
            if (ordered_ring_list.size() == ring_list.size())
                break;
            for (;;) {
                for (long pl = 0; pl < vertex_to_poly_map[current_vert].size(); ++pl) {
                    long poly = vertex_to_poly_map[current_vert][pl];
                    long id = 0;
                    for (; id < 3; ++id)
                        if (poly_buffer[poly*3+id] == current_vert)
                            break;
                    long id1 = (id+2)%3;
                    long id2 = (id1+2)%3;
                    if (poly_buffer[poly*3+id1] == current_prev_ring_link) {
                        long fvert = poly_buffer[poly*3+id2];
                        if (vertex_to_ring_map[fvert] == ring_id && !verts_in_ordered_list[fvert]) {
                            current_vert = fvert;
                            goto found_next_vertex;
                        }
                    }
                }
                for (long vt = 0; vt < vertex_link_map[current_prev_ring_link].size(); ++vt) {
                    long link_vert = vertex_link_map[current_prev_ring_link][vt];
                    if (vertex_to_ring_map[link_vert] == ring_id && !verts_in_ordered_list[link_vert]) {
                        current_vert = link_vert;
                        goto found_next_vertex;
                    }
                }
                ++prev_ring_vert_pos;
                current_prev_ring_link = rings[ring_id-1][prev_ring_vert_pos];
            }
        found_next_vertex:
            continue;
        }
        rings.push_back(ordered_ring_list);
        prev_ring_list = ordered_ring_list;
        ++ring_id;
    }
}

void CTriangleStripifier2::BuildCacheOptimizedVertexList(
    const CArray<unsigned short>& poly_buffer,
    const CArray<CArray<long> >& vertex_to_poly_map,
    const CArray<CArray<unsigned short> >& vertex_link_map,
    const CArray<unsigned short>& vertex_to_ring_map,
    const CArray<CArray<unsigned short> >& rings,
    CArray<unsigned short>& dest_vert_list)
{
    long vertex_count = vertex_to_poly_map.size();
    dest_vert_list.clear();
    CArray<bool> verts_processed(vertex_count, false);
    CArray<long> vert_cache_stamp(vertex_count, -1L);
    long current_cache_stamp = 0;
    for (long ring = 0; ring < rings.size(); ++ring) {
        for (long vt = 0; vt < rings[ring].size(); ++vt) {
            long vert = rings[ring][vt];
            long look_ahead_stamp = current_cache_stamp+1;
            if (ring > 0 && ring < rings.size()-1) {
                for (long lavt = 0; lavt < rings[ring+1].size(); ++lavt) {
                    long lavert = rings[ring+1][lavt];
                    bool found_linked_vert = false;
                    ++look_ahead_stamp;
                    for (long lv = 0; lv < vertex_link_map[lavert].size(); ++lv) {
                        long link_vert = vertex_link_map[lavert][lv];
                        if (vertex_to_ring_map[link_vert] == ring) {
                            if (vert_cache_stamp[link_vert] >= 0) {
                                if (look_ahead_stamp-vert_cache_stamp[link_vert] >= 16)
                                    goto skip_to_next_ring;
                                found_linked_vert = true;
                            } else if (link_vert == vert) {
                                if (look_ahead_stamp-(current_cache_stamp+1) >= 16)
                                    goto skip_to_next_ring;
                                found_linked_vert = true;
                            }
                        }
                    }
                    if (!found_linked_vert)
                        break;
                }
            }
            verts_processed[vert] = true;
            dest_vert_list.push_back(vert);
            ++current_cache_stamp;
            vert_cache_stamp[vert] = current_cache_stamp;
        }
    skip_to_next_ring:
        continue;
    }
}

long CTriangleStripifier2::FindBestStartVertex(const CArray<unsigned short>& poly_buffer,
    const CArray<CArray<long> >& vertex_to_poly_map, const CArray<CArray<unsigned short> >& vertex_link_map)
{
    long vertex_count = vertex_to_poly_map.size();
    float best_score = 0.0f;
    long best_start_vert = -1;
    for (long start_vert = 0; start_vert < vertex_count; ++start_vert) {
        if (vertex_to_poly_map[start_vert].size() == 0)
            continue;
        long surround_vert = vertex_link_map[start_vert][0];
        long start_surround_vert = surround_vert;
        for (long verts_searched = 0; verts_searched < vertex_link_map[start_vert].size(); ++verts_searched) {
            for (long pl = 0; pl < vertex_to_poly_map[surround_vert].size(); ++pl) {
                long poly = vertex_to_poly_map[surround_vert][pl];
                long id = 0;
                for (; id < 3; ++id)
                    if (poly_buffer[poly*3+id] == surround_vert)
                        break;
                long id1 = (id+1)%3;
                long id2 = (id1+1)%3;
                if (poly_buffer[poly*3+id1] == start_vert) {
                    surround_vert = poly_buffer[poly*3+id2];
                    if (surround_vert == start_surround_vert)
                        goto skip_to_next_start_vert;
                    break;
                }
            }
        }
        {
            CArray<unsigned short> vertex_to_ring_map;
            CArray<unsigned short> vertex_to_ring_pos_map;
            CArray<CArray<unsigned short> > rings;
            BuildRings(start_vert, poly_buffer, vertex_to_poly_map, vertex_link_map, vertex_to_ring_map, vertex_to_ring_pos_map, rings);
            CArray<unsigned short> vertex_list;
            BuildCacheOptimizedVertexList(poly_buffer, vertex_to_poly_map, vertex_link_map, vertex_to_ring_map, rings, vertex_list);
            float score = CalcSectionScore(vertex_list, poly_buffer, vertex_to_poly_map);
            if (score > best_score) {
                best_score = score;
                best_start_vert = start_vert;
            }
            if (best_score == MAX_SECTION_SCORE)
                break;
        }
    skip_to_next_start_vert:
        continue;
    }
    if (best_score == 0.0f) {
        for (long start_vert = 0; start_vert < vertex_count; ++start_vert) {
            if (vertex_to_poly_map[start_vert].size() == 0)
                continue;
            CArray<unsigned short> vertex_to_ring_map;
            CArray<unsigned short> vertex_to_ring_pos_map;
            CArray<CArray<unsigned short> > rings;
            CArray<unsigned short> vertex_list;
            BuildRings(start_vert, poly_buffer, vertex_to_poly_map, vertex_link_map, vertex_to_ring_map, vertex_to_ring_pos_map, rings);
            BuildCacheOptimizedVertexList(poly_buffer, vertex_to_poly_map, vertex_link_map, vertex_to_ring_map, rings, vertex_list);
            float score = CalcSectionScore(vertex_list, poly_buffer, vertex_to_poly_map);
            if (score > best_score) {
                best_score = score;
                best_start_vert = start_vert;
            }
            if (best_score == MAX_SECTION_SCORE)
                break;
        }
    }
    if (best_score == 0.0f) {
        for (long start_vert = 0; start_vert < vertex_count; ++start_vert) {
            if (vertex_to_poly_map[start_vert].size() == 0)
                continue;
            return start_vert;
        }
    }
    return best_start_vert;
}

