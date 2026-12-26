C={}; exec(open(M+'cb4_C_PRIMTAB_2/readme_items.py').read(),C)
TITLE='particle contexts, cloth simulations and two-base renderers write whole class tables, NROWS rows'
SUBJECT=C['SUBJECT']; BODY=C['BODY']; PROBLEM=C['PROBLEM']; OPEN=C['OPEN']; I=C['ITEMS']
ITEMS=[I[1],I[2],I[3].replace('| 0x00BCE070 |','| 0x00B84470 | no landed name; its object held a second copy of the destructor 0x00B84390 | `CEngineSubPrimitiveRenderer::CEngineSubPrimitiveRenderer()`; the destructor is declared there and written by its own row only |\n| 0x00BCE070 |'),I[4],I[5],I[6],I[7]]
V='the class with its whole virtual list, as the class table in Fable.exe'
WHAT={'FABLE_RETAIL_CENGINECLOTHRENDERER_IMPLICIT_DTOR':'the destructor is left to the compiler, as the type records of the PDBs have it','FABLE_RETAIL_VT_CENGINECLOTHSIMULATION2DANIMATEDMESH':V,'FABLE_RETAIL_VT_CENGINECLOTHSIMULATIONANIMATEDMESH':V,'FABLE_RETAIL_VT_CENGINECLOTHSIMULATIONSTATICMESH':V,
'FABLE_RETAIL_CENGINEPRIMITIVEMANAGERFLARESPRITES_TYPED_MEMBERS_CTOR':'the members with their types and the constructor 0x00BCE070; no layout change','FABLE_RETAIL_CENGINESIMULATIONBASE_CTOR':'the protected constructor 0x00B80900 with its body','FABLE_RETAIL_CENGINESIMULATIONMANAGER_GETNEXTSIMSTEPOFFSET':'the inline member `GetNextSimStepOffset`',
'FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_DTOR_DECL':'the destructor 0x00B84390 is declared and not written in the class','FABLE_RETAIL_CPARTICLECONTEXT_CTOR_BODY':'the body of the constructor in the class'}

ITEMS=list(ITEMS)+['''**The letter of CShaderBase, open until C_SHADERBASE_1.** Both PDBs declare the destructor of CShaderBase protected; engine/CShaderBase.h declares it public, and the home 0x00987D10 is `??_GCShaderBase@@UAEPAXI@Z` at HEAD. Four rows of this kit hold copies of the destructor and of the deleting destructor under the public letter. 0x00BB5040, 0x00BC7E90 and 0x00BCE070 hold them so at HEAD already. 0x00B8B630 changes: at HEAD it had the PDBs' letter from a class model of its own, now it has the name of its home, as one address has one name. C_SHADERBASE_1 gives the header the PDBs' letter and corrects all rows that see it, these four included.''']

TESTS='Two test files change, those of 0x00B81E60 and 0x00B84030 (above). The tests of the other rows stay as they are. Every row\'s test was run with the new text and passes.'
