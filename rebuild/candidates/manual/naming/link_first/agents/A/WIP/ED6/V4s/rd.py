import os
p=os.environ['S']+'/keep/ED6/F7/README2.in'; s=open(p).read()
def one(a,b):
    global s; assert s.count(a)==1,(s.count(a),a); s=s.replace(a,b)
one("- **25 more tests now run the row's own object:** 24 thin rows and 0x00C4AFD0. Four of them reject the object of the head: 0x00C8B880, 0x00C8B9D0 and 0x00C8CB70 do not link with it, 0x00C93C40 fails. The other 21 pass with the head's object too; the function in it was already equal, so they cannot tell the two apart.",
"- **24 more tests now run the row's own object:** 23 thin rows and 0x00C4AFD0. Four of them reject the object of the head: 0x00C8B880, 0x00C8B9D0 and 0x00C8CB70 do not link with it, 0x00C93C40 fails. The other 20 pass with the head's object too; the function in it was already equal, so they cannot tell the two apart. 0x00C9FEA0 ran its object before; its test now also checks which of the two forms a class is written in, and has names for the rest of the larger object.")
one('| 0x00C8C3E0 | 233 | 138 | 138 |','| 0x00C8C3E0 | 233 | 138 | 140 |')
one('\n- **One instruction changed at a time,**',"\n  Compared variant by variant: every variant that was rejected before is rejected now. In 0x00C8C3E0 two were at first rejected only by chance, through what lay on the stack; the test now makes sure of it, and counts one more call. These six tests need the larger object and do not link with the head's.\n\n- **One instruction changed at a time,**")
one('In the own functions of the 25 rows 419 of 460 are rejected (0x00C8BB10 has no instruction that the tool changes). The 41 that pass:','In the own functions of the 25 rows (the 24 and 0x00C9FEA0) 421 of 460 are rejected; 0x00C8BB10 has no instruction that the tool changes. The 39 that pass:')
i=s.index('  - 5 give the same result for every'); j=s.index('  The other 21 that pass for',i)
s=s[:i]+'''  - 3 give the same result for every value that occurs.
  - 1 in 0x00C8B9B0 changes the upper half of the returned -131. It shows only when the lowest bit of edx happens to be 0 at the call, also a gap.
'''+s[j:]
one("25 more tests run the row's own object.`","24 more tests run the row's own object.`"); open(p,'w').write(s)
