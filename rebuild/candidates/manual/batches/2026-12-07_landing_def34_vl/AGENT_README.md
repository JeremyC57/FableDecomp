# runs/vl (DEF34 scope 2): 0x00512630 std::vector<long>(n, value, a) ported onto stlport/fable_containers.h (lands AFTER runs/vs)

| row | old self | new self | grade |
|---|---|---|---|
| 0x00512630 (91 B, `ret 0Ch`) | ??0?$vector@KV?$allocator@K@std@@@std@@QAE@IABKABV?$allocator@K@1@@Z (row-local) | ??0?$vector@JV?$allocator@J@std@@@std@@QAE@IABJABV?$allocator@J@1@@Z | strict RELOCATION_MATCH PASS |

- Identity (DEF33 NAME_FIXES / R33-1): typed caller CTCInventoryAbilities::CTCInventoryAbilities 0x005F3C33 builds the Ego_r.pdb
  ExperienceSpentOnAbilities vector<long> member; the binder 0x00F3BDD0 already spells vector<long>; no identical-COMDAT folding in retail.
  Retail callers (E8 scan): 0x004FFAB8 / 0x004FFAE7 (0x004FF920), 0x005141E4, 0x005F3C33, 0x00AB220C, 0x00F3BAE4, 0x00F3BE1D, 0x00F3CA6A,
  0x00F3CFE8, 0x00F3D9BE. Their landed HEAD objects (gen/census_lib.sh) never reference the old vector<unsigned long> spelling; five of them
  define this exact symbol with a body identical to our leaf (evidence/SYMEQ.txt). 0x005F3BCF binds a made-up ??0CLongFillVector@@... line
  here (NAME_FIXES; not this run's witness).
- Source: the shared header, no opt-in; explicit instantiation of the fill constructor only. Test: comment line only.
- TABLE_CHANGES: none (no line names the old self). Catalog name ("std::vector<unsigned long,std::allocator<unsigned long> >") should
  follow the self at landing.
- Gates (evidence/): no warnings; relsym 0; ppcheck same x2; no ??_7. pk_all new: 11 NOADDR + 1 NEQ, the _Vector_base<long>(n,a) copy read
  at 0x005D82F3 through the mis-bound line run vs deletes; with --addrs 0x0050FA40 it is EQ 56=56, and symeq shows it identical
  (e431ad58c385, R33-3's hash) to the copies of 6 landed objects (0x00514160, 0x00AB2160, 0x00F3BA70, 0x00F3BDD0, 0x00F3CF50, 0x00F3D980).
- EXPECTED_MOVES: none (0x00512630's status does not move).
