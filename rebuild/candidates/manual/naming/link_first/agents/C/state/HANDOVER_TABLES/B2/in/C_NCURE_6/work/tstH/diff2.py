import sys
r=sys.argv[1];sys.argv=['x']
import tg
s=open('tests/%s.cpp'%r).read().replace('{ ++g_fails; printf("case %d ran','{ ++g_fails; { int z = 0; while (g_log[z] == g_cases[i].log[z]) ++z; printf("POS %d of %d %d: %02x %02x\\n", z, (int)strlen(g_log), (int)strlen(g_cases[i].log), g_log[z], g_cases[i].log[z]); } printf("case %d ran')
q=tg.run(r,s);print('\n'.join(l for l in q.split('\n') if l.startswith('POS')) or q[:500])
