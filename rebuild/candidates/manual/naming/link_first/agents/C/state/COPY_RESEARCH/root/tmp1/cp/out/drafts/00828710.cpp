// CRegionConnectionGraph::InitialiseGraph(const CCharString&, const CWorldMap&) -- build the region connection graph from its text.
// Leaf: ?InitialiseGraph@CRegionConnectionGraph@@QAEXABVCCharString@@ABVCWorldMap@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00828710, 1289 bytes, thiscall `ret 8`, no EH frame; the TU is /Gr (the STLport helpers
//   __copy 0x00828CD0 / __destroy_aux 0x00519050 and the Update sort 0x008298F0 take their first arguments in ecx/edx).
// Shape: FableWin.pdb 0x027DABF0 statement for statement (every callee resolved through its thunk to the PDB name): clear, reserve(80),
//   the parser loop `!AtEnd() && ReadAsSymbol() == "\""`, DisplayProgress, the region lookup, Insert(region_id, CCountedPointer(new
//   node)), the `":` list of `"name"` entries with push_back, `GraphNodes.clear(); return;` on a missing closing quote (FableWin's
//   failed ASSERT text compiles away), back().second->InitialiseConnections(connections), SkipPastNewline, then Update().
// STLport: FABLE_RETAIL_STLP_VECTOR_C makes vector::operator='s body visible, so c2 knows `Connections = connections` never captures
//   the local vector and keeps its three words in ebp/edi/esi across every parser call, as retail does (declaration only,
//   FABLE_RETAIL_STLP_VECTOR_ASSIGN: DIFFER(1309v1289)). FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26 gives the push_back<long>
//   pick-any copy its owner's (0x00485FF3) size-mode body; the leaf is unchanged by it.
// Pick-any: the vector<long>::operator= copy is the 184-byte size-mode text of 0x00454886 (stlport/fable_vector_long_assign_size.h).
// Classes: CRegionConnectionGraph / CRegionConnectionNode have no shared header; row-local models with the Ego_r.pdb members
//   (GraphNodes; RegionID, Connections, MostRecentSearchID, FirstNodeInSearch; retail STLport vector 12 bytes) and the FableWin.pdb
//   inline members (??0CRegionConnectionNode@@QAE@J@Z, InitialiseConnections: `Connections = connections`, vector operator= 0x00454886).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#include "stlport/fable_vector_long_assign_size.h"   // before every other header: vector<long>::operator= as Fable.exe holds it (0x00454886)
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CVectorMap.h"
#include "engine/CStringParser.h"
#include "engine/NProgressDisplay.h"
#include "engine/CWorldMap.h"

class CRegionConnectionNode {
public:
    CRegionConnectionNode(long region_id) : RegionID(region_id), MostRecentSearchID(0), FirstNodeInSearch(0) {}
    void InitialiseConnections(const std::vector<long>& connections) { Connections = connections; }
    long RegionID;                          // +0x00
    std::vector<long> Connections;          // +0x04
    long MostRecentSearchID;                // +0x10
    long FirstNodeInSearch;                 // +0x14
};

class CRegionConnectionGraph {
public:
    void InitialiseGraph(const CCharString& graph_data, const CWorldMap& world_map);
    CVectorMap<long, CCountedPointer<CRegionConnectionNode> > GraphNodes;    // +0x00
};

void CRegionConnectionGraph::InitialiseGraph(const CCharString& graph_data, const CWorldMap& world_map)
{
    GraphNodes.clear();
    GraphNodes.reserve(80);
    CStringParser parser(graph_data);
    while (!parser.AtEnd() && parser.ReadAsSymbol() == "\"") {
        NProgressDisplay::DisplayProgress("Initialise Region Graph", -1.0f, false, false);
        CCharString region_name = parser.ReadAsStringUntilString("\"");
        long region_id = world_map.GetRegionNumberFromName(region_name);
        if (region_id > 0) {
            GraphNodes.Insert(region_id, CCountedPointer<CRegionConnectionNode>(new CRegionConnectionNode(region_id)));
            std::vector<long> connections;
            if (parser.SkipPastString("\":")) {
                while (parser.SkipPastNextItemIfIs("\"")) {
                    CCharString connected_region_name = parser.ReadAsStringUntilString("\"");
                    long connected_region_id = world_map.GetRegionNumberFromName(connected_region_name);
                    if (connected_region_id > 0)
                        connections.push_back(connected_region_id);
                    if (!parser.SkipPastString("\"")) {
                        GraphNodes.clear();
                        return;
                    }
                    parser.SkipPastNextItemIfIs(",");
                }
                GraphNodes.back().second->InitialiseConnections(connections);
            }
        }
        parser.SkipPastNewline();
    }
    GraphNodes.Update();
}