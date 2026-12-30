# after the check of 29 December: inputs for the places that no case could tell apart
def sub(r,key,a,b,n=1):
    s=SPEC[r][key];assert s.count(a)==n,(r,key,a,s.count(a));SPEC[r][key]=s.replace(a,b)
def more(r,*c):SPEC[r]['cases']=SPEC[r]['cases']+list(c)
for r_,s_ in SPEC.items():
    if NUM in s_.get('pre',''):s_['pre']=s_['pre'].replace(NUM,NUM.replace('char t[30];','Look(); Put("number(%ld) ", (long)n); char t[30];'))
sub('005c7452','pre','(D)(first + 3)','(D)(first + (long)Answer("have", 3))')
more('005c7452',('GetGlobalIndexFromClassIndex=30;GetDamageMultiplierFromAugmentationSet=1.5;part:CObjectAugmentationsDef=200;have=1;slots=2',1500,'one augmentation'))
sub('005d8978','pre','At(self, g_pos += 10); NewText(a.v[0], b);',"At(self, g_pos += 10); NewText(a.v[0], b); if (b[0] == '0') *(D*)a.v[0] = 0;")
sub('005d8978','init','"[];[];" }','"[];[];", "0", "[0", "[]0" }')
more('005d8978',('SkipPastWholeString=1,0',0x350,'the opening bracket is a text without memory'),('SkipPastWholeString=1,0;number=5,51',0x360,'the closing bracket is one'),('SkipPastWholeString=1,0;number=5,51',0x370,'the semicolon is one'))
sub('005f1b10','init','NewWords(self + 0x188, 12, 1, 7);','NewWords(self + 0x188, 12, 1, 7); Give(Take(64));')
sub('005f1b10','fill','if (o->counted) { FIELD(o->at, 0x148','if (o->counted) { FIELD(o->at, 0x28, long) = 4000 + atol(o->name + 3); FIELD(o->at, 0x148')
sub('005f64dd','init','"1 2 3 4 5 6 7 8 9" }','"1 2 3 4 5 6 7 8 9", "6" }')
more('005f64dd',('IsChild=0;GetNumAssignableSpecialMoveButtons=1,4',0x500,'back, and the rows have become longer than the list'))
more('005f694d',('GetGlobalIndexFromClassIndex=30;GetNumAssignableSpecialMoveButtons=4',0x11,'one'),('GetGlobalIndexFromClassIndex=30;GetNumAssignableSpecialMoveButtons=4',0x30,'nothing assigned, but something saved'))
sub('00600b60','pre','memcpy(n + 4, pair, 0x28);','memcpy(n + 4, pair, 0x28); ((char*)(n + 5))[0x18] = 1;')
SPEC['00600b60']['fill']+=' if (!strcmp(name, "PeekWorld")) { FIELD(o->at, 0x20, D) = (D)Make("search tools", 0x10)->at; FIELD(o->at, 0x24, D) = (D)Make("not the search tools", 0x10)->at; }'
sub('00607330','pre','k[5] = (D)Take(12 * m); k[6] = k[7] = k[5] + 12 * m;','k[5] = (D)Take(12 * m + 12); k[6] = k[5] + 12 * m; k[7] = k[6] + 12;')
sub('00607330','pre','CHECK(at.node == head);','CHECK(at.node == head && ((D*)head)[1] == head && ((D*)last.node)[1] == last.node);')
sub('00607330','side','int n = 3;','int n = (int)Answer("items", 3);')
more('00607330',('IsBook=1;items=5',0,'five books: the third and the fifth need a larger list of numbers'))
sub('0063fd40','pre','Object* v = Make(b, 0x28); ','Object* v = Make(b, 0x50); FIELD(v->at, 0x2c, long) = 0; ')
for r_ in('0063fd40','00863ca0','0066a1e0'):
    if r_!='0063fd40':sub(r_,'pre','Object* v = Make(b, 0x28); ','Object* v = Make(b, 0x50); FIELD(v->at, 0x2c, long) = 0; ')
    sub(r_,'pre','Put1(0, 1, 0, 1, "coarse beyond");','Put1(0, 1, 0, 1, "coarse beyond"); Put1(0, 1, 1, 1, "coarse");')
SPEC['0064a639']['init']+=' FIELD(self, 0x3d, char) = 1;'
more('0064a639',('IsOpen=1;IsChild=0;graphic=9;places=1',0,'one place where a level was earned'))
sub('00659800','init','60, 5); Place("other kind"','60, 8); Place("other kind"')
sub('00659800','init','Place("three", 10, 200, 5);','Place("three", (float)Answer("third", 10), (float)Answer("third y", 200), 0);')
more('00659800',('GetFrame=200;op=1;third=10;third y=70.1',2,'two exits nearly as far: the height decides'),('GetFrame=200;op=1,1,0;radius=80',1,'the exit is inside the circle, and no guard is near'))
sub('0065c2d0','init','FIELD(self, 0xa0, long) = 200;','FIELD(self, 0xa0, long) = 201;')
sub('00707b10','init','FIELD(self, 0x40, D) = FIELD(self, 0x44, D) = g + 12 * (set & 15);','FIELD(self, 0x40, D) = g + 12 * (set & 15); FIELD(self, 0x44, D) = FIELD(self, 0x40, D) + 12;')
sub('00707b10','init','D g = (D)Take(12 * (set & 15) + 12);','D g = (D)Take(12 * (set & 15) + 12); FIELD(g, 12 * (set & 15), D) = 0; FIELD(g, 12 * (set & 15) + 4, long) = 99; FIELD(g, 12 * (set & 15) + 8, float) = 9;')
SPEC['0078809b']['side']='if (!strcmp(name, "Init") && !Stack(self)) { Put("starts "); for (int k = 0x18; k < 0x20; k += 4) { Value(FIELD(a[0], k, D), 0); Put(" "); } }'
i_=SPEC['00863ca0']['init'];a_=i_.index('Object* tools');b_=i_.index('Object* body');SPEC['00863ca0']['init']=i_[:a_]+'Through(game); Through(Named("game\'s"));\n'+i_[b_:]
SPEC['008bc1a0']['init']+=' FIELD(creature->at, 0x90, char) = 3;'
sub('008dd7e0','pre','within %g of %g %g) ", r[3], r[0], r[1]);','within %g of %g %g %g) ", r[3], r[0], r[1], r[2]);')
sub('00970f30','init','for (int k = 0; k < 0x200; k += 4) FIELD(brain->at, k, D) = (D)creature->at; for (int k = 4; k < 0x1c; k += 4) FIELD(self, k, D) = (D)brain->at;','for (int k = 0; k < 0x200; k += 4) FIELD(brain->at, k, D) = (D)Make("another", 0x10)->at; FIELD(brain->at, 0x18, D) = (D)creature->at; for (int k = 8; k < 0x1c; k += 4) FIELD(self, k, D) = (D)creature->at; FIELD(self, 4, D) = (D)brain->at;')
more('005cacb9',('IsMeleeWeaponClass=1,0,0;GetGlobalIndexFromClassIndex=30',4,'no bow in the hand, but a bow in the list'))
sub('0064a639','side','D v = p[k]; if (v == 0x5a5a5a5a) Put("?"); else if ((v & 0xffff0000) == 0x5a5a0000 ||','D v = p[k]; bool part = v >> 24 == 0x5a || v >> 24 == 0xa5; if (part) { D fill = v >> 24; int n = 1; while (n < 4 && (v >> (24 - 8 * n) & 0xff) == fill) ++n; v = n < 4 ? v & 0xffffffff >> 8 * n : 0; Put(n < 4 ? "?" : "? "); if (n == 4) continue; } if (')
sub('0077d5b0','side','if (v == 0x5a5a5a5a) Put("? ");','if (v == 0x5a5a5a5a || v == 0xa5a5a5a5) Put("? ");')
sub('005cacb9','init','Has(sword, 72, "sword part");','Has(sword, 72, "sword part", !(set & 16));')
SPEC['005cacb9']['side']+=' if (!strcmp(name, "GetDamage") && !Find(self)) { Put("of "); Value(self, 0); Put(" "); }'
more('005cacb9',('IsMeleeWeaponClass=1,0;GetGlobalIndexFromClassIndex=30',16,'the thing in the hand has no weapon part: the damage is asked of the null pointer, as in Fable.exe'))
sub('0064db2b','side','"000000100111" }','"000000100111", "010111" }')
more('0064db2b',('level=3;list=8',0,'no row behind the assigned one; in the row before it only the place that is asked first is taken'))
sub('005d8978','init','FIELD(self, 0x14, D) = 0;','FIELD(self, 0x14, D) = 0; FIELD(self, 0x17, char) = (char)Answer("done", 0);')
more('005d8978',('done=1',0x300,'the context has found everything already: the name is not asked for'))
sub('00621a20','init','if (c) FIELD(c, 0xc, D) = Def(k + 1);','if (c) { FIELD(c, 0xc, D) = Def(k + 1); if (k == 2) { Component(o, 105, (D)Make("kind105", 16)->at); Component(o, 106, (D)Make("kind106", 16)->at); Component(o, 110, (D)Make("kind110", 16)->at); Component(o, 111, (D)Make("kind111", 16)->at); } FIELD(o->at, 0x40, D) = FIELD(o->at, 0x48, D) - 8; }')
del SPEC['0077d5b0']   # its test is the landed one, tstH/tests
for r_ in('0063fd40','0066a1e0','00863ca0'):sub(r_,'special','r[3] = 4;','r[3] = (long)Answer("tall", 4);')
more('0063fd40',('GetMapwhoPosition=10;tall=8',1,'a higher area: more rows of cells in both layers'))
more('0066a1e0',('GetMapwhoPosition=10;tall=8',1,'a higher area: more rows of cells in both layers'),('GetMapwhoPosition=12.85;maps=1',0,'the nearest one is just outside'),('GetMapwhoPosition=12.6;maps=1',0,'and just inside'),('GetMapwhoPosition=13.1;maps=1',0,'outside by both distances together'))
