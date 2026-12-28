def sub(f,*prs):
    t=open(f).read()
    for a,b in prs:
        assert t.count(a)==1,(f,a[:70],t.count(a));t=t.replace(a,b)
    open(f,'w').write(t)
sub('conf.py',
("(CP+'b2/M*.jsonl',CP+'b2/drafts/'),(CP+'b2/Q*.jsonl',CP+'b2/drafts/'),(CP+'out/PAIR.jsonl',CP+'out/drafts/'),(CP+'out/H*.jsonl',CP+'out/drafts/'),\n       (CP+'out/FIX*.jsonl',CP+'out/drafts/')]                                   # repairs of flagged drafts: always last",
 "(CP+'out/H*.jsonl',CP+'out/drafts/'),(CP+'b2/M*.jsonl',CP+'b2/drafts/'),(CP+'b2/Q*.jsonl',CP+'b2/drafts/'),\n       (CP+'out/FIX*.jsonl',CP+'out/drafts/'),(CP+'out/PAIR.jsonl',CP+'out/drafts/'),(CP+'out/S[0-9]*.jsonl',CP+'out/drafts/'),(CP+'b2/R*.jsonl',CP+'b2/drafts/')]   # order of DECISIONS.md 30: repairs, two-version families, second look\nFINISHED=[WS+'out/tmp_S3/v/',WS+'out/tmp_S3/v_cure/']                                # finished texts <row>.cpp that belong to naming answers (gen15.py tries them; the later folder first)\nHDR_DROP={'stlport/fable_vector_ccharstring_speed.h'}      # DECISIONS.md 33: not landed; inc_Q07 fable_vector_ccharstring_grow_speed.h stands"),
("005bb85a 005bbc4e']","005bb85a 005bbc4e',\n          '0065d507 0065d533 0065d5a0 0065da6b 00660ae2 00660cce 00660d49 00660787 00660894 0066090a 00660980 006609f6 00660a6c','0059339a 0058f9bc']"),
("are respelled with 005bbc4e')]","""are respelled with 005bbc4e'),
         ('00ef4b40','flag /d2inlT36 goes (proved with empty flags)'),
         ('00d701c0 00707b10','main reads this rewrite closely before the kit is handed over'),
         ('00d45060','takes the naming edit 00cdbfb0 after 00cd344a and 00cd3d2e'),
         ('0059339a 0058f9bc','0059339a gets its full Leaf (_Select1st + allocator) with or before 0058f9bc'),
         ('0088a5e0 0088aa30 006b6b30','without FABLE_RETAIL_..._FLOAT_COPY_CALLED (no cure); 008894a0 stays as in the tree'),
         ('00cd27b4','real name ??1?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@QAE@XZ BEFORE the rows with that copy; then its lines in link_order_first.tsv (table of A: README line)'),
         ('006e7ab0','??1CMovieImpPointer / ??1CResourcePImp are stand-ins: ??1?$CCountedPointer@VCScriptGameResourceObjectMovieBase@@@@QAE@XZ'),
         ('0098dfd0 009f9cd0 00a01b10 00af6550 00905330 00ab37f0 00a98760 00a987b0','helper = the FUNCTION template DestroyDirectly<X> in an unnamed namespace, with a marker line; class templates DirectUse / CImplicitDestructorEmission are not allowed'),
         ('0065d507 0065d533 0065d5a0 0065da6b','one kit with their 28 user sources (ready texts tmp1/ws/out/tmp_S3/v and v_cure) and 00660ae2 00660cce 00660d49'),
         ('00708600 0075f3e0 007092b0 007094d0','needs the header hunks of B_CALLERNAMES_5')]
# the same for kits by the beginning of their name
KITNOTE2=[('C_WHDR_','no header with text for every reader: engine/CPersonalScript_EmptyScript.h, engine/CPersonalScript_alextestScript.h, engine/NGraphicAppearance_CTCGraphicAppearance_HelperPoint.h stand in the kit of their readers'),
          ('C_WHDR_','`// Inline-budget:` line is missing at: CDecal.h 174, CDefClassBase.h 69, CDefinitionManager.h 421, CQuestManager.h 859 867, fable_containers.h 1551 1857, fable_map.h 1436, fable_nuisystem_list_owners.h 14, fable_vector_long_speed.h 56 (line numbers of ord/read/hdr, 18:00)'),
          ('C_WHDR_STL','fable_vector_bool_grow_size.h and fable_vector_bool_overflow_size.h define the same member: each gets an #error (typedef guard for MSVC as in the first) against the other')]"""))
sub('stage.py',("    for l in open(ORD+'NOHOME.tsv')","    for g,x in KITNOTE2:\n        if k.startswith(g):print('NOTE\\t-\\t'+x)\n    for l in open(ORD+'NOHOME.tsv')"))
