#define FABLE_RETAIL_TRIANGLE_BOOL_INSERT
#define FABLE_RETAIL_TRIANGLE_BOOL_FILL
#define FABLE_RETAIL_STLP_BOOL_FILL_OWNER_PASS26
#define FABLE_RETAIL_STLP_BOOL_VECTOR_SIZE_OWNERS_PASS26
// Leaf: ?FindBestStartVertex@CTriangleStripifier2@@AAEJABV?$CArray@G@@ABV?$CArray@V?$CArray@J@@@@ABV?$CArray@V?$CArray@G@@@@@Z
// Flags: /Gr /d2inlT70
// Retail: 0x00F3E120, 1411 bytes.
// The whole original stripifier compiland (Codex next-50 rank 7). Its other members land as include-only rows of this file
// (0x00F3B970, 0x00F3BA70, 0x00F3CF50, 0x00F3D200, 0x00F3D830, 0x00F3D980, 0x00F3EA50, 0x00F3F3A0, 0x00F3F5A0, 0x00F3F820, 0x00F3F890).
// Not yet: FillInTriStrip 0x00F3BDD0, GetMeshIslandSubsection 0x00F3D320 and BuildVertexAndPolyMaps 0x00F3E6B0 keep their own
// sources (the bodies or header switches here grade DIFFER). The index-list GenerateTriangleListAndStrip 0x00F3EA50 matched
// (B12B 2026-12-08): polys_done counts per polygon inside the poly_order loop, and the vertex_used loop re-reads poly_buffer[i].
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

static const float MAX_SECTION_SCORE = 1.0e30f;

#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "fable_assert.h"
#define FABLE_RETAIL_C3DTRIANGLE2_SETVERTEXINDEX
#include "engine/C3DTriangle2.h"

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
