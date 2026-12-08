// CParticleProgram::OptimiseSpringOrder(CArray<CParticleDistanceConstraint>&) const -- order springs by breadth-first distance from fixed particles.
// Flags: /Gr
// Leaf: ?OptimiseSpringOrder@CParticleProgram@@QBEXAAV?$CArray@VCParticleDistanceConstraint@@@@@Z
// Retail: Fable.exe 0x00AE2E20, 1293 bytes, RELOCATION_MATCH (B12A run 17: chunk 849 Codex pass 12 body on rebuild/include + the
//   FABLE_RETAIL_CARRAY_PUSHBACK_FASTPATH opt-in in engine/CArray.h; the TU is /Gr: std::sort 0x00AE7DC0 and __destroy_aux 0x00AE76E0 are fastcall).
// Callees: CArray<set<unsigned long> >(n) out of line 0x00AE7880 (plain inline ctor; VC7.1 keeps it out of line itself), vector<unsigned long>::
//   _M_insert_overflow 0x00464ACE (CArray<unsigned long>::push_back fast path at the seed site), set<unsigned long>::insert 0x00514C10,
//   std::sort<pair<long,unsigned long>*> 0x00AE7DC0 (FABLE_RETAIL_STLP_SORT2), __destroy_aux<set<unsigned long>*> 0x00AE76E0, memmove, malloc, free,
//   DELTA_NOTIONAL_ZERO 0x0129BA3C.
// Types: FableWin.pdb OptimiseSpringOrder (0x03338010) calls CArray<set<unsigned long> >(I), CArray<long>(I,const long&), CArray<unsigned long>::push_back,
//   CArray<pair<long,unsigned long> >, CArray<CParticleDistanceConstraint>(const&): the locals below.
// Pick-any: ?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z -- this object's copy differs from retail 0x004292C0
//   (bound at HEAD); the leaf does not reference it (its set-iterator increments are expanded): debt, queued.
// Pick-any: ?_M_insert_overflow@?$vector@KV?$allocator@K@std@@@std@@IAEXPAKABKABU__true_type@2@I_N@Z -- LEAF-REFERENCED (seed-site call
//   0x00AE2F36). This object's copy is the /O2 body (216 B); retail 0x00464ACE is the size-mode owner (188 B, landed row). The retail TU
//   expands the /O2 body at the BFS site (0x00AE3010 malloc / 0x00AE3033 memmove / 0x00AE3050 free), so declaration-only is ruled out and
//   every copy-EQ text measured moves the leaf (B12A run 17: PASS30 1207v1293 with the copy still NEQ; size-pragma specialization 1175v1293;
//   row-end size pragma 1477v1293). Held for the coordinator (2026-11-24 debt case).
#define FABLE_RETAIL_CPARTICLEPROGRAM
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_SET_COPY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_SORT2
#define FABLE_RETAIL_CARRAY_PUSHBACK_FASTPATH
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CParticleProgram.h"
#include "engine/CParticleDistanceConstraint.h"
extern const float DELTA_NOTIONAL_ZERO;
void CParticleProgram::OptimiseSpringOrder(CArray<CParticleDistanceConstraint>&springs)const
{
 unsigned long no_particles=InitialSimulation.Size;
 CArray<std::set<unsigned long> >vertex_connections(no_particles);
 for(unsigned long c_spring=0;c_spring<springs.size();++c_spring){const CParticleDistanceConstraint&spring=springs[c_spring];vertex_connections[spring.Index1].insert(spring.Index2);vertex_connections[spring.Index2].insert(spring.Index1);}
 CArray<long>egde_distances(no_particles,-1);
 CArray<unsigned long>particle_list;
 for(unsigned long c_particle=0;c_particle<no_particles;++c_particle){if(InitialSimulation.SimulationAlphas[c_particle]<DELTA_NOTIONAL_ZERO){egde_distances[c_particle]=0;particle_list.push_back(c_particle);}}
 long current_dist=1;
 while(!particle_list.empty()){
  CArray<unsigned long>next_particle_list;
  for(unsigned long c_particle=0;c_particle<particle_list.size();++c_particle){unsigned long here=particle_list[c_particle];const std::set<unsigned long>&connection_list=vertex_connections[here];for(std::set<unsigned long>::iterator itr=connection_list.begin();itr!=connection_list.end();++itr){unsigned long there=*itr;if(egde_distances[there]==-1){egde_distances[there]=current_dist;next_particle_list.push_back(there);}}}
  particle_list.swap(next_particle_list);
  ++current_dist;
 }
 CArray<std::pair<long,unsigned long> >sorted_order;
 for(unsigned long c_spring=0;c_spring<springs.size();++c_spring){const CParticleDistanceConstraint&spring=springs[c_spring];long dist=egde_distances[spring.Index1]+egde_distances[spring.Index2];sorted_order.push_back(std::pair<long,unsigned long>(dist,c_spring));}
 std::sort(sorted_order.begin(),sorted_order.end());
 CArray<CParticleDistanceConstraint>springs_copy(springs);
 for(unsigned long c_spring=0;c_spring<springs.size();++c_spring)springs[c_spring]=springs_copy[sorted_order[c_spring].second];
}