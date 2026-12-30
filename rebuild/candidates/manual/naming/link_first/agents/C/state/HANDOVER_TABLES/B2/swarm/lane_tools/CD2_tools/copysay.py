import sys
f=sys.argv[1]; extra=sys.argv[2] if len(sys.argv)>2 else ''; t=open(f).read(); a="- Copies: C's reader found no copy that differs from its home in any object, used or unused."
assert t.count(a)==1; open(f,'w').write(t.replace(a,"- Copies: `stagecheck.sh`, which reads every copy in an object against its home in Fable.exe, found none that differs, used or unused; `usedcopies.py` found none either."+extra))
