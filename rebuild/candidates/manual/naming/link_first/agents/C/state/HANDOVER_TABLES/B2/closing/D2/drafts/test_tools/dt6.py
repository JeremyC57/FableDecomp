"""dt6.py [ROW..]: behaviour tests of the destructors 0057846f 00606f80 0061a500 007795a0 00784bd0 0077c440 00731db0 and of Validate 0075d9a0 -> d6/tests/ROW.cpp"""
import sys; A=sys.argv[1:]; sys.argv=['x']; src=open('$S/lanes/CD2/d6/gen6.py').read().split("if __name__=='__main__':")[0]; exec(src)
H=0x21004000
LABEXTRA.update({0x414ea0:'vector-',0x440c40:'vector-',0x57988c:'tree-',0x579faa:'tree-',0x579fc1:'tree-',0x579616:'tree-',0x5796ab:'tree-',0x6196d0:'erase',0x613ae0:'erase',0x623560:'erase'})
FAKE='''struct Component { virtual void* Delete(unsigned flags) { CHECK(flags == 1); sprintf(g_log + strlen(g_log), "component%ld ", number); return this; } long number; } g_components[2];      // slot 0 deletes
template<> std::vector<NUISystem::CComponent*>::iterator std::vector<NUISystem::CComponent*>::erase(iterator position)
{
    Log("erase", this); memmove(position, position + 1, (char*)_M_finish - (char*)(position + 1)); --_M_finish; return position;
}
void WriteErase(std::vector<NUISystem::CComponent*>* p) { p->erase(p->begin()); }
'''
def explog(r,obj,heap,thing={}):
    pre=bytearray(0x400)
    for k,v in obj.items(): struct.pack_into('<I',pre,k,v)
    lg,ob,bl,u=emu.run(int(r,16),[0],pre=bytes(pre),heapd=heap,thing=thing); return logstr([x for x in lg if x[0] not in('delete',)]),ob
def g(r,c,title,exp,data,main,more=()):
    CUR[:]=[r]; sh=c.split('::')[-1]; t=open(D+f'src/{r}.cpp').read(); m=next((x.start() for x in re.finditer(r'^'+sh+r'::~'+sh,t,re.M)),-1)
    pre=t[:m] if m>0 else open(D+'src/'+title[2]+'.cpp').read(); pre=pre[:re.search(r'^'+sh+r'::'+sh+r'\(',pre,re.M).start()] if m<0 else pre
    pre='\n'.join(l for l in pre.split('\n') if not l.startswith('//') and not re.match(r'\s*#\s*pragma optimize',l) and l.strip()); pre=re.sub(r'\bnamespace NGraphicAppearance \{\s*$','',pre)
    if 'fable_string.h' not in pre: pre='#define FABLE_RETAIL_CCHARSTRING\n#include "fable_string.h"\n'+pre.replace('#define FABLE_RETAIL_CCHARSTRING\n','')
    if c.startswith('CTCInventory'): pre+='\nnamespace NInventory { class CItem { public: ~CItem() { } long words[5]; }; }          // complete, for the destructor of the base'
    if 'BoastingCrowd' in c: pre=GMD(pre)
    U=objinfo(r); undn(U); body='// Stand-ins for the functions that the object calls or has in its class table. Each notes that it ran.\n'+CORE; done=set()
    for x in U+MORE.get(r,[]):
        if x in done or x in('??3@YAXPAX@Z','??_7type_info@@6B@') or x.startswith('_') or x.startswith(('??0CTCBase@@','??1CTCBase@@','??1'+sh+'@','??0'+sh+'@','??1?$map@')) or re.match(r'\?\?[01]CBaseClass(NonCopyable)?@@',x) or any(k in x for k in more): continue
        done.add(x); body+=define(x,c,())
    if '// ??' in body: print(r,[l for l in body.split('\n') if '// ??' in l][:6])
    body=re.sub(r'// \?\? [^\n]*\n','',body)
    open(D+f'tests/{r}.cpp','w').write(f'// Behaviour test for 0x{r.upper()} {title[0]}. It links the row\'s own object.\n// {exp}\n'+HEAD%pre.rstrip('\n')+body+data+f'''static unsigned char g_object[0x400];
static void Destroy() {{ g_log[0] = 0; g_quiet = false; (({c}*)g_object)->{'' if r=='004e160c' else c+'::'}~{sh}(); }}
int main()
{{
    g_obj = (char*)g_object;
'''+main+f'''    if (g_fails) {{ printf("log %s\\n", g_log); return 1; }}
    printf("{pat(r)}\\n");
    return 0;
}}
'''); print(r,'written')
def want(r):
    if r=='0057846f':
        l,ob=explog(r,{},{})
        g(r,'CTCInventoryExperience',('CTCInventoryExperience::~CTCInventoryExperience()',),'From the code in Fable.exe: every component of the vector at +0xc is deleted through its slot 0 and erased; the pointers at +0x1c4, +0x1d8 and +0x1dc become 0; the members go in the reverse order of their declaration, then the base.',FAKE,f'''    void* list[3] = {{ &g_components[0], &g_components[1], 0 }}; g_components[0].number = 1; g_components[1].number = 2;
    At<void*>(g_object, 0xc) = list; At<void*>(g_object, 0x10) = list + 2; At<void*>(g_object, 0x14) = list + 3;
    At<void*>(g_object, 0x1c4) = At<void*>(g_object, 0x1d8) = At<void*>(g_object, 0x1dc) = g_blob;
    Destroy();
    CHECK(strcmp(g_log, "component1 erasec component2 erasec {l}") == 0);
    CHECK(At<void*>(g_object, 0x1c4) == 0 && At<void*>(g_object, 0x1d8) == 0 && At<void*>(g_object, 0x1dc) == 0 && At<void*>(g_object, 0x10) == list);
    memset(g_object, 0, sizeof g_object); Destroy();
    CHECK(strcmp(g_log, "{l}") == 0);
''',more=('?erase@?$vector@PAVCComponent',))
    if r in('00606f80','0061a500'):
        mp=r=='00606f80'; trees=(0x218,0x144) if mp else (0x16c,); obj={};heap={};n=0; cxx=''
        for t in trees:
            nd=H+0x100*n; n+=1; obj[t]=nd; obj[t+4]=1; heap[nd+4]=0x77; heap[nd+8]=nd; heap[nd+12]=nd; cxx+=f'    At<TreeNode*>(g_object, 0x{t:x}) = Head(); At<long>(g_object, 0x{t+4:x}) = 1;                     // a map with something in it\n'
        if mp: nd=H+0x800; obj[0x24c]=nd; heap[nd]=nd; heap[nd+4]=nd; cxx+='    { Node* n = (Node*)malloc(0x10); n->next = n->prev = n; At<Node*>(g_object, 0x24c) = n; }\n'
        # one element with a string in the vectors that have strings
        sv={0x150:(4,0),0x15c:(4,0),0x168:(4,0),0x18c:(28,4)} if mp else {0x140:(8,4)}
        for k,(sz,o) in sv.items():
            v=H+0x1000+0x100*n; n+=1; obj[k]=v; obj[k+4]=v+2*sz; obj[k+8]=v+2*sz; cxx+=f'    Two(0x{k:x}, {sz});\n'
        flag=0x240 if mp else None
        if mp: obj[flag&~3]=1
        l,ob=explog(r,obj,heap)
        c='CTCInventoryMap' if mp else 'CTCInventoryQuests'
        data='''struct Component { virtual void* Delete(unsigned flags) { CHECK(flags == 1); sprintf(g_log + strlen(g_log), "component%ld ", number); return this; } long number; } g_components[2];      // slot 0 deletes
static unsigned char* g_field;
static TreeNode* Head() { TreeNode* n = (TreeNode*)calloc(1, 0x80); n->parent = (TreeNode*)0x77; n->left = n->right = n; return n; }
static void Two(int offset, int size)          // a vector with two elements
{
    char* start = (char*)calloc(2, size); At<char*>(g_field, offset) = start; At<char*>(g_field, offset + 4) = At<char*>(g_field, offset + 8) = start + 2 * size;
}
'''
        zero=("CHECK(At<void*>(g_object, 0x188) == 0 && At<void*>(g_object, 0x214) == 0);" if mp else "")
        l2='component1 component2 '+l
        first=f'''    void* list[4] = {{ &g_components[0], {'0, ' if mp else ''}&g_components[1] }}; g_components[0].number = 1; g_components[1].number = 2; g_field = g_object;
''' if True else ''
        fill=lambda b: cxx+f'''    At<void*>(g_object, 0xc) = list; At<void*>(g_object, 0x10) = list + {3 if mp else 2}; At<void*>(g_object, 0x14) = list + 4;
'''+(f'    At<bool>(g_object, 0x240) = {b}; At<void*>(g_object, 0x188) = At<void*>(g_object, 0x214) = g_blob;\n' if mp else '')
        main=first+fill('false')+f'''    Destroy();
    CHECK(strcmp(g_log, "{l2}") == 0 && At<void*>(g_object, 0x10) == list); {zero}
'''
        if mp: main+=f'''    memset(g_object, 0, sizeof g_object);                          // as an inventory screen: the components stay
'''+fill('true')+f'''    Destroy();
    CHECK(strcmp(g_log, "{l}") == 0 && At<void*>(g_object, 0x10) == list + 3); {zero}
'''
        g(r,c,(f'{c}::~{c}()',),'From the code in Fable.exe: '+('without the flag at +0x240 ' if mp else '')+'every component of the vector at +0xc is deleted through its slot 0 and the vector is emptied; '+('the pointers at +0x188 and +0x214 become 0; ' if mp else '')+'the members go in the reverse order of their declaration, then the base.',data,main)
    if r in('0077c440','00731db0'):
        sp=r=='0077c440'; c='NGraphicAppearance::CTCGraphicAppearanceSprite' if sp else 'CTCSpotLight'
        if sp:
            l,_=explog(r,{4:THING},{},{0x64:THING+0x800}); d,_=explog(r,{4:THING},{},{0x64:THING+0x800,0x90:0x100})
            g(r,c,(f'{c}::~CTCGraphicAppearanceSprite()',0,'0077c3e0'),'From the code in Fable.exe: the component part at +0xc is unregistered from the graphic appearance of the thing (at +0x64) unless the thing is dead (bit 0 at +0x91); then the base goes.','',f'''    At<void*>(g_object, 4) = g_thing; At<void*>(g_thing, 0x64) = g_blob;
    Destroy(); CHECK(strcmp(g_log, "{l}") == 0);
    At<void*>(g_object, 4) = g_thing; g_thing[0x91] = 1;
    Destroy(); CHECK(strcmp(g_log, "{d}") == 0);
''')
        else:
            l,_=explog(r,{},{}); g(r,c,(f'{c}::~{c}()',0,'00731d40'),'From the code in Fable.exe: the light at +0x20 becomes 0, the counted definition is given back (slot 1 runs for the last reference), then the base goes.','struct Def { virtual void First() { } virtual void Delete() { strcat(g_log, "deleted "); } long references; } g_def;\n',f'''    for (int i = 0; i < 3; ++i) {{
        memset(g_object, 0, sizeof g_object); At<void*>(g_object, 0x20) = g_blob; At<void*>(g_object, 0x18) = i ? &g_def : 0; g_def.references = i;
        Destroy();
        CHECK(strcmp(g_log, i == 1 ? "deleted {l}" : "{l}") == 0 && At<void*>(g_object, 0x20) == 0 && g_def.references == (i ? i - 1 : 0));
    }}
''')
    if r=='004e160c':
        l,_=explog(r,{},{})
        g(r,'CTCDPhysicalObstruction',('CTCDPhysicalObstruction::~CTCDPhysicalObstruction()',0,'004df14b'),'From the code in Fable.exe: the three handles at +0x48, +0x40 and +0x38 give their primitives back in this order; a primitive whose last handle goes is told first (slot 3) and then deleted (slot 1). The vector at +0x2c and the base follow.','''struct Primitive {
    virtual void v0() { CHECK(!"slot 0"); } virtual void Delete() { sprintf(g_log + strlen(g_log), "delete%ld ", number); } virtual void v2() { CHECK(!"slot 2"); }
    virtual void OnLastHandleReleased(void* handle) { sprintf(g_log + strlen(g_log), "last%ld ", number); Log("handle", handle); CHECK(references == 1); }
    long references; long number;
} g_primitives[3];
''',f'''    for (int k = 0; k < 9; ++k) {{                                 // references of the three primitives: k % 3 for the middle one, no primitive for 0
        memset(g_object, 0, sizeof g_object); char expected[256] = ""; new (g_object) CTCDPhysicalObstruction(*(CThing*)g_thing);      // the row\'s own table, whose slot 0 calls the destructor
        for (int i = 2; i >= 0; --i) {{
            int references = i == 1 ? k % 3 : 1 + k / 3 % 2; g_primitives[i].references = references; g_primitives[i].number = i; At<void*>(g_object, 0x3c + 8 * i) = references ? &g_primitives[i] : 0;
            if (references == 1) sprintf(expected + strlen(expected), "last%d handle%x delete%d ", i, 0x38 + 8 * i, i);
        }}
        strcat(expected, "{l}"); Destroy();
        CHECK(strcmp(g_log, expected) == 0);
        for (int j = 0; j < 3; ++j) CHECK(g_primitives[j].references <= 1 && At<void*>(g_object, 0x3c + 8 * j) == 0);
    }}
''')
    if r=='007795a0':
        MAPS=re.search(r"MAPS='''(.*?)'''",open(D+'hand6.py').read(),re.S)[1]
        g(r,'CTCDRegionExit',('CTCDRegionExit::~CTCDRegionExit()',),'From the code in Fable.exe: only with the flag at +0xd and the byte at +0xdf of the world does it end the letter box mode of the display at +0x28 of the main component; then the living hero\'s region display finishes. The pointer at +0x2a and the base go in every case.',MAPS+'''CMainGameComponent* CMainGameComponent::PMainGameComponent = (CMainGameComponent*)g_blob;
static unsigned char g_display[0x10], g_worldBytes[0x100], g_region[0x40]; static bool g_noHero;
const CWorld& CTCBase::PeekWorld() const { return *(const CWorld*)g_worldBytes; }
CPlayerManager& CTCBase::GetPlayerManager() { strcat(g_log, "manager "); return *(CPlayerManager*)(g_blob + 0x100); }
CPlayer& CPlayerManager::GetMainPlayer() { CHECK((void*)this == (void*)(g_blob + 0x100)); return *(CPlayer*)(g_blob + 0x200); }
CThingPlayerCreature* CPlayer::GetPControlledCreature() const { CHECK((void*)this == (void*)(g_blob + 0x200)); return g_noHero ? 0 : (CThingPlayerCreature*)g_thing; }
void CDisplayEngine::EndLetterBoxMode() { CHECK((void*)this == (void*)g_display); strcat(g_log, "end "); }
void CTCRegionDisplay::FinishShowingRegionName() { CHECK((void*)this == (void*)g_region); strcat(g_log, "finish "); }
''','''    At<void*>(g_blob, 0x28) = g_display; SetComponent(TCI_REGION_DISPLAY, g_region);
    for (int i = 0; i < 16; ++i) {
        memset(g_object, 0, sizeof g_object); g_object[0xd] = i & 1; g_worldBytes[0xdf] = (i & 2) != 0; g_noHero = (i & 4) != 0; g_thing[0x91] = (i & 8) != 0;
        Destroy();
        CHECK(strcmp(g_log, (i & 3) != 3 ? "ptr-2a base-0 " : i == 3 ? "end manager finish ptr-2a base-0 " : "end manager ptr-2a base-0 ") == 0);
    }
''',more=('PeekWorld@CTCBase','GetPlayerManager@CTCBase','GetMainPlayer','GetPControlled','EndLetterBox','FinishShowing','PMainGameComponent'))
    if r=='00784bd0':
        MAPS=re.search(r"MAPS='''(.*?)'''",open(D+'hand6.py').read(),re.S)[1]
        g(r,'CTCCreatureGroupBoastingCrowd',('CTCCreatureGroupBoastingCrowd::~CTCCreatureGroupBoastingCrowd()',),'From the code in Fable.exe: with a living hero at +0x24 the crowd goes to state 0, one opinion source is cleared for each one counted at +0x3c, and the boasting component of the hero is told. The pointer and the base go in every case.',MAPS+'''static unsigned char g_worldBytes[0x100], g_boast[0x40]; static CBaseObject* g_hero;
CBaseObject* CBaseIntelligentPointer::GetPItem() const { CHECK((char*)this == g_obj + 0x24); return g_hero; }
CWorld& CTCBase::GetWorld() const { return *(CWorld*)g_worldBytes; }
void COpinionReactionManager::ClearOpinionSource(CThing& thing, bool all) { CHECK((void*)this == (void*)(g_blob + 0x80) && (void*)&thing == (void*)g_thing && all); strcat(g_log, "clear "); }
void CTCBoastingCrowdControl::OnKillCrowd(CThing& thing) { CHECK((void*)this == (void*)g_boast && (void*)&thing == (void*)g_thing); strcat(g_log, "kill "); }
void CTCCreatureGroupBoastingCrowd::EnterCrowdState(CTCCreatureGroupBoastingCrowd::EBoastingCrowdState state) { CHECK((char*)this == g_obj); sprintf(g_log + strlen(g_log), "state%d ", (int)state); }
''','''    At<void*>(g_worldBytes, 0x74) = g_blob + 0x80;
    static const char* const expected[5] = { "ptr-24 group-0 ", "ptr-24 group-0 ", "state0 ptr-24 group-0 ", "state0 clear clear ptr-24 group-0 ", "state0 clear clear kill ptr-24 group-0 " };
    for (int i = 0; i < 5; ++i) {
        memset(g_object, 0, sizeof g_object); At<long>(g_object, 0x3c) = i == 2 ? 0 : 2; g_hero = i == 0 ? 0 : (CBaseObject*)g_thing; g_thing[0x91] = i == 1; SetComponent(TCI_BOASTING_CROWD_CONTROL, i == 4 ? g_boast : 0);
        Destroy();
        CHECK(strcmp(g_log, expected[i]) == 0 && At<long>(g_object, 0x3c) == (i < 2 ? 2 : 0));
    }
''',more=('GetPItem','GetWorld@CTCBase','ClearOpinionSource','OnKillCrowd','EnterCrowdState'))
for r in A or ['004e160c','0057846f','00606f80','0061a500','0077c440','00731db0','007795a0','00784bd0']: want(r)
