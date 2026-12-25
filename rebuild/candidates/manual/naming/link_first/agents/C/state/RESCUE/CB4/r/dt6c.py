# dt6c.py: row comments of C_DEFTAB_6 that describe HEAD's local models -> the shared headers
D='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/C_DEFTAB_6/src/'
def ed(r,*subs):
    p=D+r+'.cpp'; t=open(p,encoding='latin-1').read()
    for a,b in subs:
        if b and b in t and a not in t: continue
        assert t.count(a)==1,(r,a[:60],t.count(a)); t=t.replace(a,b)
    open(p,'w',encoding='latin-1').write(t)
ed('00455f3c',('CPersistContext (Ego_r.pdb, 0x2c bytes; no engine header):','engine/CPersistContext.h (0x2c bytes):'),
 ('The 8-byte frame is the CPersistContext_TransferableSubComponent<CTCNoiseDef> wrapper {vtable 0x012338FC, value*}.','The 8-byte frame is the wrapper of engine/CPersistContext_TransferableSubComponent.h (table 0x012338FC, value*).'))
ed('004e9c39',('// _global::Construct_ShopItemDef_004e9c39(CShopItemDef*, const CShopItemDef&) --','// std::_Construct(CShopItemDef*, const CShopItemDef&) --'),
 ('so the memberwise copy constructor is spelled out and __forceinline.','so the header\'s switch FABLE_RETAIL_CSHOPITEMDEF_COPY_FORCEINLINE spells it out.'),
 ('// Layout from engine/CShopItemDef.h (PDB: Type +0x28, Item_* +0x2C..+0x44, sizeof 0x48); modelled locally because the\n// generated header is a flat byte-packed POD (no base class, no virtual), which cannot express the base copy\n// constructor. CDefClassBase is 0x25 bytes byte-packed (landed 0x006250B0 model).\n','// Layout: engine/CShopItemDef.h (Type +0x28, Item +0x2C, 0x48 bytes) with its whole class table.\n'))
for r in('004eac30','004eaf7e'):
    ed(r,('// Header debt: the def base is modelled by its retail size (0x25 bytes, packed) with its out-of-line copy constructor.\n','// Layout: engine/%s.h with its whole class table.\n'%('CPrizeScoreDef' if r=='004eac30' else 'CShoveHaPennyRegionDef')))
ed('004ebdf1',('engine/CParentDefClassBase.h flattens the vptr\n//   into a packed 0x3D-byte body, so the polymorphic base is modelled locally.\n','Class: engine/CCardPositionsDef.h with its\n//   whole class table.\n'))
ed('004ed161',(' -- the landed 0x004E9C39 / 0x004E9BDA model, local\n//   because engine/CShopItemDef.h is a flat POD that cannot express the base class.\n',': engine/CShopItemDef.h with its whole class table.\n'))
ed('004edb3e',('Score +0x28 + Mult +0x2C -- the 0x004ED161 model.','Score +0x28 + Mult +0x2C: engine/CPrizeScoreDef.h with its whole class table.'))
for r in('007d10c0','007d10f0'): ed(r,('// Header debt: engine/CDefClassBase.h is a flat layout without the base chain / constructor.\n',''))
ed('007d22f0',('// Layout: local model (engine/CDefClassBase.h is the flattened POD view; the copy needs the polymorphic class).\n','// Layout: engine/CShoveHaPennyRegionDef.h with its whole class table.\n'))
ed('007d2370',('// Model: local -- the generated engine/CDefClassBase.h is pack(1) at 0x25 bytes, which would put Start at +0x25; retail\n//   has it at +0x28.\n','// Layout: engine/CShoveHaPennyRegionDef.h with its whole class table.\n'))
ed('00f2d270',('// No engine header exists for CFeatDef: modelled locally from struct_layouts_egor.tsv.\n','// Class: engine/CFeatDef.h with its whole class table.\n'))
