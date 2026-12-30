// Leaf: ?FindBestStartVertex@CTriangleStripifier2@@AAEJABV?$CArray@G@@ABV?$CArray@V?$CArray@J@@@@ABV?$CArray@V?$CArray@G@@@@@Z
// Flags: /Gr /GS /d2inlT70
// Retail: 0x00F3E120, 1411 bytes.
// The whole original stripifier compiland (Codex next-50 rank 7). Its other members land as include-only rows of this file
// (0x00F3B970, 0x00F3BA70, 0x00F3CF50, 0x00F3D200, 0x00F3D830, 0x00F3D980, 0x00F3EA50, 0x00F3F3A0, 0x00F3F5A0, 0x00F3F820, 0x00F3F890).
// FillInTriStrip 0x00F3BDD0, FillInPolygons 0x00F3C990, GetMeshIslandSubsection 0x00F3D320 and BuildVertexAndPolyMaps 0x00F3E6B0
// have own rows; since H04 (2026-12-28) their copies here equal retail too (/GS: the cookies of FillInPolygons and of vector<C3DTriangle2>::_M_fill_insert 0x00A96F00), and so do the unit's
// STLport copies (vector<bool> growth 0x004676EF / 0x00467831, vector<long> 0x00440F00, vector<CArray<long> > 0x00AFE4B0 / 0x00AFE5C0).
// The index-list GenerateTriangleListAndStrip 0x00F3EA50 matched (B12B 2026-12-08): polys_done counts per polygon inside the poly_order loop, and the vertex_used loop re-reads poly_buffer[i].
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_BOOL_VECTOR_SIZE_OWNERS_PASS26
#define FABLE_RETAIL_STLP_TRUE_TAG_POD
#define FABLE_RETAIL_STLP_BOOL_VECTOR_GROW_SIZE_OWNERS
#define FABLE_RETAIL_VERTEX_BLOCK_BOOL_FILL_PASS30
#define FABLE_RETAIL_STRIPIFIER_BOOL_FILL_CALL_PASS33
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26
#define FABLE_RETAIL_STLP_VECTOR_LONG_CLEAR_OWNER_PASS32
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

static const float MAX_SECTION_SCORE = 1.0e30f;

#include "fable_assert.h"
#define FABLE_RETAIL_C3DTRIANGLE2_SETVERTEXINDEX
#include "engine/C3DTriangle2.h"

namespace std {
// Homes called by this unit and kept elsewhere; the callers do not depend on their bodies.
template<> vector<long>& vector<long>::operator=(const vector<long>&);                                        // 0x00454886
template<> void vector<C3DTriangle2>::_M_insert_overflow(C3DTriangle2*, const C3DTriangle2&, const __false_type&, size_type, bool);   // 0x00A71550
// Inline-budget: FABLE_FORCEINLINE uninitialized_fill_n<long*, size_t, long> -- vector<long>::_M_fill_insert 0x00440F00 expands it (276 bytes; with plain `inline` it has 280).
template<> FABLE_FORCEINLINE long* uninitialized_fill_n<long*, size_t, long>(long* first, size_t n, const long& x)
{
    return __uninitialized_fill_n(first, n, x, __true_type());
}
// FITTED (chosen by grading, not proven to be retail's spelling): STLport writes these two __false_type loops with `for`, as the home rows
// 0x00AFE5C0 / 0x00AFE4B0 do. With `for` at this unit's /d2inlT70 VC7.1 calls CArray<long>'s copy constructor in them (46 and 42 bytes);
// with `while` it expands it as retail does (115 and 127 bytes), and still calls 0x00514160 from 0x00AFE6F0 and 0x00AFE7C0.
template<> inline CArray<long>* __uninitialized_copy<CArray<long>*, CArray<long>*>(CArray<long>* first, CArray<long>* last, CArray<long>* result, const __false_type&)
{
    CArray<long>* cur = result;
    while (first != last) {
        _Construct(&*cur, *first);
        ++first;
        ++cur;
    }
    return cur;
}
template<> inline CArray<long>* __uninitialized_fill_n<CArray<long>*, size_t, CArray<long> >(CArray<long>* first, size_t n, const CArray<long>& x, const __false_type&)
{
    CArray<long>* cur = first;
    while (n > 0) {
        _Construct(&*cur, x);
        --n;
        ++cur;
    }
    return cur;
}
} // namespace std

void CTriangleStripifier2::GenerateTriangleListAndStrip(const CArray<C3DTriangle2>& triangles, CArray<C3DTriangle2>& triangleList,
                                                        CArray<unsigned short>& strip)
{
    if (triangles.size() == 0) {
        triangleList.clear();
        strip.clear();
        return;
    }
    CArray<unsigned short> indices(triangles.size() * 3);
    CArray<unsigned short> listIndices;
    unsigned short* index = &indices[0];
    for (unsigned long i = 0; i < triangles.size(); ++i) {
        index[i * 3] = triangles[i].GetVertexIndex(0);
        index[i * 3 + 1] = triangles[i].GetVertexIndex(1);
        index[i * 3 + 2] = triangles[i].GetVertexIndex(2);
    }
    GenerateTriangleListAndStrip(indices, listIndices, strip);
    triangleList.resize(triangles.size());
    const unsigned short* listIndex = &listIndices[0];
    for (unsigned long i = 0; i < triangles.size(); ++i) {
        triangleList[i].SetVertexIndex(0,listIndex[i * 3]);
        triangleList[i].SetVertexIndex(1,listIndex[i * 3 + 1]);
        triangleList[i].SetVertexIndex(2,listIndex[i * 3 + 2]);
    }
}

void CTriangleStripifier2::ReorderTriangleListInPlace(unsigned short* indices, long numTriangles)
{
    CArray<unsigned short> triangles;
    long numIndices = numTriangles * 3;
    for (long i = 0; i < numIndices; ++i)
        triangles.push_back(indices[i]);
    CArray<unsigned short> reordered;
    CArray<unsigned short> strips;
    GenerateTriangleListAndStrip(triangles, reordered, strips);
    for (long i = 0; i < numIndices; ++i)
        indices[i] = reordered[i];
}

void CTriangleStripifier2::BuildVertexAndPolyMaps(
    const CArray<unsigned short>& poly_buffer,
    CArray<CArray<long> >& vertex_to_poly_map,
    CArray<CArray<unsigned short> >& vertex_link_map)
{
    vertex_to_poly_map.clear();
    for (long pl = 0; pl < poly_buffer.size() / 3; ++pl) {
        FABLE_RETAIL_ASSERT(poly_buffer[pl * 3] != poly_buffer[pl * 3 + 1]);
        FABLE_RETAIL_ASSERT(poly_buffer[pl * 3] != poly_buffer[pl * 3 + 2]);
        FABLE_RETAIL_ASSERT(poly_buffer[pl * 3 + 1] != poly_buffer[pl * 3 + 2]);
        for (long i = 0; i < 3; ++i) {
            long index = poly_buffer[pl * 3 + i];
            if (vertex_to_poly_map.size() <= index)
                vertex_to_poly_map.resize(index + 1);
            vertex_to_poly_map[index].push_back(pl);
        }
    }
    long vertex_count = vertex_to_poly_map.size();
    vertex_link_map.clear();
    vertex_link_map.resize(vertex_count);
    for (long vt = 0; vt < vertex_count; ++vt) {
        for (long pi = 0; pi < vertex_to_poly_map[vt].size(); ++pi) {
            long poly = vertex_to_poly_map[vt][pi];
            for (long i = 0; i < 3; ++i) {
                long index = poly_buffer[poly * 3 + i];
                if (index == vt)
                    continue;
                bool already_added = false;
                for (long n = 0; n < vertex_link_map[vt].size(); ++n) {
                    if (vertex_link_map[vt][n] == index) {
                        already_added = true;
                        break;
                    }
                }
                if (!already_added)
                    vertex_link_map[vt].push_back((unsigned short)index);
            }
        }
    }
}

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

float CTriangleStripifier2::CalcSectionScore(const CArray<unsigned short>& vert_list,
    const CArray<unsigned short>& poly_buffer, const CArray<CArray<long> >& vertex_to_poly_map)
{
    CArray<bool> poly_mask;
    long poly_count = CalcSectionPolyMask(poly_buffer, vertex_to_poly_map, vert_list, poly_mask);
    if (poly_count == 0)
        return 0.0f;
    CArray<unsigned short> new_vert_list(vert_list);
    StripUnusedVerts(new_vert_list, vertex_to_poly_map, poly_mask);
    long unfinished_vertex_count = 0;
    for (long vt = 0; vt < new_vert_list.size(); ++vt) {
        bool finished = true;
        long vert = new_vert_list[vt];
        for (long pl = 0; pl < vertex_to_poly_map[vert].size(); ++pl) {
            long poly = vertex_to_poly_map[vert][pl];
            if (!poly_mask[poly]) {
                finished = false;
                break;
            }
        }
        if (!finished)
            ++unfinished_vertex_count;
    }
    if (unfinished_vertex_count == 0)
        return MAX_SECTION_SCORE;
    else
        return (float)poly_count / unfinished_vertex_count;
}

long CTriangleStripifier2::CalcSectionPolyMask(const CArray<unsigned short>& poly_buffer,
    const CArray<CArray<long> >& vertex_to_poly_map,
    const CArray<unsigned short>& vertex_list, CArray<bool>& mask)
{
    CArray<bool> polys_processed(poly_buffer.size()/3, false);
    CArray<bool> verts_in_section(vertex_to_poly_map.size(), false);
    CArray<long> vert_cache_stamp(vertex_to_poly_map.size(), -0x40000000L);
    long current_cache_stamp = 0;
    for (long vt = 0; vt < vertex_list.size(); ++vt) {
        long vert = vertex_list[vt];
        verts_in_section[vert] = true;
        ++current_cache_stamp;
        vert_cache_stamp[vert] = current_cache_stamp;
    }
    mask.clear();
    mask.resize(poly_buffer.size()/3, false);
    long poly_count = 0;
    for (long vt = 0; vt < vertex_list.size(); ++vt) {
        long vert = vertex_list[vt];
        for (long pl = 0; pl < vertex_to_poly_map[vert].size(); ++pl) {
            long poly = vertex_to_poly_map[vert][pl];
            if (!polys_processed[poly]) {
                if (verts_in_section[poly_buffer[poly*3]] &&
                    verts_in_section[poly_buffer[poly*3+1]] &&
                    verts_in_section[poly_buffer[poly*3+2]]) {
                    long min_stamp = ((vert_cache_stamp[poly_buffer[poly*3]] < vert_cache_stamp[poly_buffer[poly*3+1]] ? vert_cache_stamp[poly_buffer[poly*3]] : vert_cache_stamp[poly_buffer[poly*3+1]]) < vert_cache_stamp[poly_buffer[poly*3+2]] ? (vert_cache_stamp[poly_buffer[poly*3]] < vert_cache_stamp[poly_buffer[poly*3+1]] ? vert_cache_stamp[poly_buffer[poly*3]] : vert_cache_stamp[poly_buffer[poly*3+1]]) : vert_cache_stamp[poly_buffer[poly*3+2]]);
                    long max_stamp = ((vert_cache_stamp[poly_buffer[poly*3]] > vert_cache_stamp[poly_buffer[poly*3+1]] ? vert_cache_stamp[poly_buffer[poly*3]] : vert_cache_stamp[poly_buffer[poly*3+1]]) > vert_cache_stamp[poly_buffer[poly*3+2]] ? (vert_cache_stamp[poly_buffer[poly*3]] > vert_cache_stamp[poly_buffer[poly*3+1]] ? vert_cache_stamp[poly_buffer[poly*3]] : vert_cache_stamp[poly_buffer[poly*3+1]]) : vert_cache_stamp[poly_buffer[poly*3+2]]);
                    if (max_stamp-min_stamp < 15) {
                        mask[poly] = true;
                        ++poly_count;
                    }
                }
                polys_processed[poly] = true;
            }
        }
    }
    return poly_count;
}

void CTriangleStripifier2::StripUnusedVerts(CArray<unsigned short>& vertex_list,
    const CArray<CArray<long> >& vertex_to_poly_map, const CArray<bool>& poly_mask)
{
    CArray<unsigned short> new_list;
    for (long vt = 0; vt < vertex_list.size(); ++vt) {
        long vert = vertex_list[vt];
        long pl = 0;
        while (pl < vertex_to_poly_map[vert].size()) {
            long poly = vertex_to_poly_map[vert][pl];
            if (poly_mask[poly]) {
                new_list.push_back(vert);
                break;
            }
            ++pl;
        }
    }
    vertex_list = new_list;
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

void CTriangleStripifier2::FillInTriStrip(const CArray<unsigned short>& poly_buffer, const CArray<CArray<long> >& vertex_to_poly_map, const CArray<unsigned short>& vertex_list, const CArray<bool>& poly_mask, CArray<unsigned short>& strip, bool, bool& reversed)
{
    unsigned long num_indices = poly_buffer.size();
    unsigned long num_verts = vertex_to_poly_map.size();
    CArray<long> vertex_list_position(num_verts, 0x80000000);
    for (unsigned long i = 0; i < vertex_list.size(); ++i)
        vertex_list_position[vertex_list[i]] = i;
    strip.clear();
    CArray<bool> poly_used(num_indices);
    CArray<bool> vertex_in_strip(num_verts);
    CArray<long> vertex_strip_index(num_verts, 0xc0000000);
    vertex_in_strip[vertex_list[0]] = true;
    vertex_in_strip[vertex_list[1]] = true;
    strip.push_back(vertex_list[0]);
    strip.push_back(vertex_list[1]);
    vertex_strip_index[vertex_list[0]] = 0;
    vertex_strip_index[vertex_list[1]] = 1;
    long strip_count = 2;
    long last_last_vertex = vertex_list[0];
    long last_vertex = vertex_list[1];
    for (unsigned long i = 2; i < vertex_list.size(); ++i) {
        long vert = vertex_list[i];
        long next_vert = -1;
        if (i < vertex_list.size() - 1)
            next_vert = vertex_list[i + 1];
        for (;;) {
            long best_vert = -1;
            long best_poly = -1;
            long best_score = 0;
            for (unsigned long j = 0; j < vertex_to_poly_map[vert].size(); ++j) {
                long poly = vertex_to_poly_map[vert][j];
                if (poly_used[poly] || !poly_mask[poly])
                    continue;
                long used = 0;
                bool later = false;
                for (long k = 0; k < 3; ++k) {
                    long pv = poly_buffer[poly * 3 + k];
                    if (vertex_in_strip[pv])
                        ++used;
                    else if (vertex_list_position[pv] > (long)i) {
                        later = true;
                        break;
                    }
                }
                if (later)
                    continue;
                if (vertex_in_strip[vert] && used < 3)
                    continue;
                if (used == 0) {
                    if (best_score < 3 && last_vertex == last_last_vertex) {
                        best_vert = vert; best_poly = -1; best_score = 3;
                    }
                    if (best_score < 2 && last_vertex != last_last_vertex) {
                        best_vert = last_vertex; best_poly = -1; best_score = 2;
                    }
                } else if (used == 1) {
                    if (best_score < 7 && last_vertex == last_last_vertex) {
                        for (long m = 0; m < 3; ++m) {
                            long a = (m + 1) % 3;
                            long b = (a + 1) % 3;
                            if (!reversed) { long t = a; a = b; b = t; }
                            if (poly_buffer[poly * 3 + m] == last_vertex && poly_buffer[poly * 3 + a] == vert && poly_buffer[poly * 3 + b] == next_vert) {
                                best_poly = -1; best_vert = vert; best_score = 7;
                                break;
                            }
                        }
                    }
                    if (best_score < 6 && last_vertex == last_last_vertex) {
                        best_vert = vert; best_poly = -1; best_score = 6;
                    }
                    if (best_score < 5 && last_vertex != last_last_vertex) {
                        best_poly = -1; best_vert = last_vertex; best_score = 5;
                    }
                } else if (used == 2) {
                    if (best_score < 13) {
                        for (long m = 0; m < 3; ++m) {
                            long a = (m + 1) % 3;
                            long b = (a + 1) % 3;
                            if (reversed) { long t = a; a = b; b = t; }
                            if (poly_buffer[poly * 3 + m] == vert && poly_buffer[poly * 3 + a] == last_last_vertex && poly_buffer[poly * 3 + b] == last_vertex) {
                                best_score = 13; best_poly = poly; best_vert = vert;
                                break;
                            }
                        }
                    }
                    if (best_score < 12 && last_vertex == last_last_vertex) {
                        for (long m = 0; m < 3; ++m) {
                            long a = (m + 1) % 3;
                            long b = (a + 1) % 3;
                            if (!reversed) { long t = a; a = b; b = t; }
                            if (poly_buffer[poly * 3 + m] == last_vertex && poly_buffer[poly * 3 + b] == vert) {
                                best_poly = -1; best_vert = poly_buffer[poly * 3 + a]; best_score = 12;
                                break;
                            }
                        }
                    }
                    if (best_score < 11 && last_vertex != last_last_vertex) {
                        for (long m = 0; m < 3; ++m) {
                            long a = (m + 1) % 3;
                            if (reversed)
                                a = (a + 1) % 3;
                            if (poly_buffer[poly * 3 + m] == vert && poly_buffer[poly * 3 + a] == last_vertex) {
                                best_poly = -1; best_vert = last_vertex; best_score = 11;
                                break;
                            }
                        }
                    }
                    if (best_score < 10 && last_vertex == last_last_vertex) {
                        best_vert = vert; best_poly = -1; best_score = 10;
                    }
                    if (best_score < 9 && last_vertex != last_last_vertex) {
                        best_poly = -1; best_vert = last_vertex; best_score = 9;
                    }
                } else {
                    if (best_score < 19) {
                        for (long m = 0; m < 3; ++m) {
                            long a = (m + 1) % 3;
                            long b = (a + 1) % 3;
                            if (reversed) { long t = a; a = b; b = t; }
                            if (poly_buffer[poly * 3 + a] == last_last_vertex && poly_buffer[poly * 3 + b] == last_vertex) {
                                best_score = 19; best_poly = poly; best_vert = poly_buffer[poly * 3 + m];
                                break;
                            }
                        }
                    }
                    if (best_score < 17 && last_vertex != last_last_vertex) {
                        for (long m = 0; m < 3; ++m) {
                            if (poly_buffer[poly * 3 + m] == last_vertex) {
                                best_poly = -1; best_vert = last_vertex; best_score = 17;
                                break;
                            }
                        }
                    }
                    if (best_score < 18 && last_vertex == last_last_vertex) {
                        for (long m = 0; m < 3; ++m) {
                            long a = (m + 1) % 3;
                            if (!reversed)
                                a = (a + 1) % 3;
                            if (poly_buffer[poly * 3 + m] == last_vertex) {
                                best_poly = -1; best_vert = poly_buffer[poly * 3 + a]; best_score = 18;
                                break;
                            }
                        }
                    }
                    if (best_score < 16 && last_vertex == last_last_vertex) {
                        best_poly = -1; best_vert = vert; best_score = 16;
                    }
                    if (best_score < 15 && last_vertex != last_last_vertex) {
                        best_poly = -1; best_vert = last_vertex; best_score = 15;
                    }
                }
            }
            if (best_vert < 0)
                break;
            if (best_poly >= 0)
                poly_used[best_poly] = true;
            strip.push_back((unsigned short)best_vert);
            if (!vertex_in_strip[best_vert]) {
                vertex_in_strip[best_vert] = true;
                vertex_strip_index[vert] = ++strip_count;
            }
            last_last_vertex = last_vertex;
            last_vertex = best_vert;
            reversed = !reversed;
        }
        if (!vertex_in_strip[vert]) {
            if (last_vertex != last_last_vertex) {
                strip.push_back((unsigned short)last_vertex);
                last_last_vertex = last_vertex;
                reversed = !reversed;
            }
            strip.push_back((unsigned short)vert);
            vertex_in_strip[vert] = true;
            vertex_strip_index[vert] = ++strip_count;
            last_vertex = vert;
            reversed = !reversed;
        }
    }
}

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

void CTriangleStripifier2::CheckForReshadedVerts(CArray<unsigned short>& strip)
{
    CArray<bool> verts_shaded;
    CArray<long> verts_cache_stamp;
    long current_stamp = 0;
    for (long n = 0; n < strip.size(); ++n) {
        long vert = strip[n];
        if (vert >= verts_shaded.size()) {
            verts_shaded.resize(vert + 1, false);
            verts_cache_stamp.resize(vert + 1, -0x40000000L);
        }
        if (current_stamp - verts_cache_stamp[vert] >= 16) {
            FABLE_RETAIL_ASSERT(!verts_shaded[vert]);
            ++current_stamp;
            verts_cache_stamp[vert] = current_stamp;
            verts_shaded[vert] = true;
        }
    }
}

void CTriangleStripifier2::GetMeshIslandSubsection(const CArray<unsigned short>& poly_buffer,const CArray<bool>& poly_mask,const CArray<CArray<long> >& vertex_to_poly_map,CArray<unsigned short>& subsection,CArray<long>& sub_section_to_global_poly_map)
{
 long num_polys=poly_buffer.size()/3;
 subsection.clear();
 sub_section_to_global_poly_map.resize(num_polys,0);
 long start_poly=0;
 for(;start_poly<num_polys;++start_poly)
  if(poly_mask[start_poly])break;
 CArray<long> poly_stack;
 CArray<unsigned short> vertex_stack;
 CArray<bool> polys_processed(num_polys);
 CArray<bool> verts_processed(vertex_to_poly_map.size());
 poly_stack.push_back(start_poly);
 polys_processed[start_poly]=true;
 while(poly_stack.size()||vertex_stack.size()){
  while(poly_stack.size()){
   long poly=poly_stack.back();
   poly_stack.pop_back();
   sub_section_to_global_poly_map[subsection.size()/3]=poly;
   for(long i=0;i<3;++i){
    long vert=poly_buffer[poly*3+i];
    subsection.push_back(vert);
    if(!verts_processed[vert]){
     verts_processed[vert]=true;
     vertex_stack.push_back(vert);
    }
   }
  }
  while(vertex_stack.size()){
   unsigned short vert=vertex_stack.back();
   vertex_stack.pop_back();
   for(long pl=0;pl<vertex_to_poly_map[vert].size();++pl){
    long poly=vertex_to_poly_map[vert][pl];
    if(!polys_processed[poly]&&poly_mask[poly]){
     poly_stack.push_back(poly);
     polys_processed[poly]=true;
    }
   }
  }
 }
}

void CTriangleStripifier2::GenerateTriangleListAndStrip(CArray<unsigned short>& poly_buffer, CArray<unsigned short>& poly_list,
    CArray<unsigned short>& strip)
{
    long num_polys = poly_buffer.size() / 3;
    if (num_polys == 0)
        return;
    long polys_done = 0;
    CArray<bool> poly_mask(num_polys, true);
    poly_list.clear();
    strip.clear();
    CArray<CArray<long> > vertex_to_poly_map;
    CArray<CArray<unsigned short> > vertex_to_vertex_map;
    BuildVertexAndPolyMaps(poly_buffer, vertex_to_poly_map, vertex_to_vertex_map);
    bool reversed = false;
    long last_vertex = -1;
    while (polys_done < num_polys) {
        CArray<long> sub_section_to_global_poly_map;
        CArray<unsigned short> subsection;
        GetMeshIslandSubsection(poly_buffer, poly_mask, vertex_to_poly_map, subsection, sub_section_to_global_poly_map);
        CArray<CArray<long> > sub_vertex_to_poly_map;
        CArray<CArray<unsigned short> > sub_vertex_to_vertex_map;
        BuildVertexAndPolyMaps(subsection, sub_vertex_to_poly_map, sub_vertex_to_vertex_map);
        long start_vertex = FindBestStartVertex(subsection, sub_vertex_to_poly_map, sub_vertex_to_vertex_map);
        CArray<unsigned short> vertex_ring;
        CArray<unsigned short> vertex_ring_position;
        CArray<CArray<unsigned short> > rings;
        BuildRings(start_vertex, subsection, sub_vertex_to_poly_map, sub_vertex_to_vertex_map, vertex_ring, vertex_ring_position, rings);
        CArray<unsigned short> vertex_list;
        BuildCacheOptimizedVertexList(subsection, sub_vertex_to_poly_map, sub_vertex_to_vertex_map, vertex_ring, rings, vertex_list);
        CArray<bool> section_poly_mask;
        bool all_polys = false;
        if (CalcSectionPolyMask(subsection, sub_vertex_to_poly_map, vertex_list, section_poly_mask)) {
            StripUnusedVerts(vertex_list, sub_vertex_to_poly_map, section_poly_mask);
            CalcSectionPolyMask(subsection, sub_vertex_to_poly_map, vertex_list, section_poly_mask);
        } else {
            section_poly_mask.clear();
            section_poly_mask.resize(subsection.size() / 3, true);
            all_polys = true;
        }
        CArray<long> poly_order;
        CArray<unsigned short> section_polys;
        CArray<unsigned short> section_strip;
        FillInPolygons(subsection, sub_vertex_to_poly_map, vertex_list, section_poly_mask, poly_order, section_polys, all_polys);
        FillInTriStrip(subsection, sub_vertex_to_poly_map, vertex_list, section_poly_mask, section_strip, all_polys, reversed);
        if (last_vertex >= 0) {
            strip.push_back(last_vertex);
            strip.push_back(section_strip[0]);
        }
        for (unsigned long i = 0; i < section_strip.size(); ++i)
            strip.push_back(section_strip[i]);
        last_vertex = strip.back();
        for (unsigned long p = 0; p < poly_order.size(); ++p) {
            ++polys_done;
            poly_mask[sub_section_to_global_poly_map[poly_order[p]]] = false;
            poly_list.push_back(section_polys[p * 3]);
            poly_list.push_back(section_polys[p * 3 + 1]);
            poly_list.push_back(section_polys[p * 3 + 2]);
        }
    }
    CArray<bool> vertex_used;
    long vertex_count = 0;
    for (long i = 0; i < num_polys * 3; ++i) {
        if (vertex_used.size() <= poly_buffer[i])
            vertex_used.resize(poly_buffer[i] + 1, false);
        if (!vertex_used[poly_buffer[i]]) {
            vertex_used[poly_buffer[i]] = true;
            ++vertex_count;
        }
    }
}
