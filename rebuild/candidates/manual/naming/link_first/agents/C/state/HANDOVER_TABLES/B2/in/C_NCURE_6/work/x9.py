N='SCRATCH/lanes/CB3/nc6/'
t=open(N+'hdr.py').read()
t=t.replace("""    for a,b in ed:
        assert t.count(a)==1,(n,t.count(a),a);t=t.replace(a,b)""","""    for a,b,*k in ed:                                                      # third value: how often the text stands there; the first place (the retail class) is meant
        assert t.count(a)==(k[0] if k else 1),(n,t.count(a),a);t=t.replace(a,b,1)""")
t=t.replace("'''+U+'#endif\\n'),(G","'''+U+'#endif\\n',2),(G").replace("'''+T+'#endif\\n')])","'''+T+'#endif\\n',2)])")
open(N+'hdr.py','w').write(t)
