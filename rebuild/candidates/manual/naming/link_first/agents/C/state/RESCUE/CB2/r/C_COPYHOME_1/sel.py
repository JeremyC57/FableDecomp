import sys,re
sys.argv=['x','/tmp','/dev/null']+sys.argv[1:]
src=open('/tmp/claude-0/s/912842151751/scratchpad/research/selof.py').read(); exec(src[:src.index('\nC={}')])
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_COPYHOME_1/v/'
for a,n,p in [('0041e6d3','a1',r'^\?\?1CAction@NUI'),('006ac140','b1','GetAllLeafThings'),('00804020','k8','GetAllThingsInRough|(remove_copy_if|__find_if).*(IsStealable|IsTargetableBehind)'),('008ccd70','c1','GetSubDef'),('0090ca60','d1','FindMostRecent'),('00ab1660','e1','_GC3DAnimationBuilder')]:
    for o in (a,n): print(a,o,[(k[:60],v) for k,v in sel(R+o+'.obj').items() if re.search(p,k)])
