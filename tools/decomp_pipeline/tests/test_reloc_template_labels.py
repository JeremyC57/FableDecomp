import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import reloc_identity

class NestedTemplateLabelTests(unittest.TestCase):
    destroy = '??$__destroy_aux@PAV?$CCountedPointer@VCOptimisedPrimitive@QuadricOptimiserInternals@@@@@std@@YIXPAV?$CCountedPointer@VCOptimisedPrimitive@QuadricOptimiserInternals@@@@0ABU__false_type@0@@Z'
    copy = '??$__uninitialized_copy@PBVCOptimisedBone@QuadricOptimiserInternals@@PAV12@@std@@YIPAVCOptimisedBone@QuadricOptimiserInternals@@PBV12@0PAV12@ABU__false_type@0@@Z'
    destroy_label = 'std::__destroy_aux<CCountedPointer<QuadricOptimiserInternals::COptimisedPrimitive> *>'
    copy_label = 'std::__uninitialized_copy<QuadricOptimiserInternals::COptimisedBone const *, QuadricOptimiserInternals::COptimisedBone *>'

    def test_two_catalog_specializations(self):
        self.assertTrue(reloc_identity.label_agrees(self.destroy, self.destroy_label))
        self.assertTrue(reloc_identity.label_agrees(self.copy, self.copy_label))

    def test_changed_identity(self):
        for old, new in [('std::', 'other::'),('CCountedPointer','CIVCountedPointer'),('QuadricOptimiserInternals','Other'),('COptimisedPrimitive', 'COptimisedBone'),(' *>', ' &>'),('__destroy_aux', '__copy_aux')]:
            with self.subTest(old=old):
                self.assertFalse(reloc_identity.label_agrees(self.destroy,self.destroy_label.replace(old,new)))
        self.assertFalse(reloc_identity.label_agrees(self.copy,self.copy_label.replace(' const *',' *')))

    def test_unsupported_type_qualifiers_fail_closed(self):
        from msvc_demangle import function_template_name
        for encoding in ['PCV', 'PDV', 'QAV', 'QBV', 'QCV', 'RAV', 'SAV', 'P8V', '$$CCV', '9V']:
            other = self.copy.replace('PBV',encoding,1)
            with self.subTest(encoding=encoding):
                self.assertEqual(function_template_name(other), '')
                self.assertFalse(reloc_identity.label_agrees(other,self.copy_label))
        for other in (self.copy[:-1], self.copy.replace('@std@@YI','@std@@?I'), self.copy.replace('COptimisedBone@','COpt#Bone@')):
            self.assertEqual(function_template_name(other),'')

    def test_token_boundaries_and_punctuation(self):
        for old, new in [('COptimisedBone const','COptimisedBoneconst'), ('COptimisedBone','COptimised Bone'), ('const *','const* const'), ('::',' : : ')]:
            with self.subTest(new=new):
                self.assertFalse(reloc_identity.label_agrees(self.copy,self.copy_label.replace(old,new)))
        self.assertTrue(reloc_identity.label_agrees(self.copy,self.copy_label.replace(' const *','   const* ').replace(', ', ' , ')))

    def test_qualified_member_template(self):
        symbol = '??$GetAllThingsInRoughArea@VCThing@@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@V?$CFilter_Bind2@VCThingFilter_HasDefGlobalIndex@@VCThingFilter_In2DRange@@@@@CThingSearchTools@@QBEXABVC2DBoxI@@ABV?$CFilter_Bind2@VCThingFilter_HasDefGlobalIndex@@VCThingFilter_In2DRange@@@@AAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z'
        label = 'CThingSearchTools::GetAllThingsInRoughArea<CThing, std::vector<CThing *, std::allocator<CThing *>>, CFilter_Bind2<CThingFilter_HasDefGlobalIndex, CThingFilter_In2DRange>>'
        self.assertTrue(reloc_identity.label_agrees(symbol, label))
        for changed in [label.replace('CThingSearchTools::', 'CWorld::'),
                        label.replace('CThing *', 'CThing const *', 1),
                        label.replace('CThingFilter_In2DRange', 'CThingFilter_IsNot')]:
            self.assertFalse(reloc_identity.label_agrees(symbol, changed))
        self.assertFalse(reloc_identity.label_agrees(symbol.replace('@@QBEX', '@@QZEX'), label))

    def test_const_class_argument_in_free_operator(self):
        from msvc_demangle import function_template_name
        symbol = '??$?8$$CBVCThingPhysical@@@@YI_NPBVCBaseObject@@ABV?$CIntelligentPointer@$$CBVCThingPhysical@@@@@Z'
        label = 'operator==<CThingPhysical const>'
        self.assertEqual(function_template_name(symbol), label)
        self.assertTrue(reloc_identity.label_agrees(symbol, label))
        for wrong in ('operator==<CThingPhysical>', 'operator!=<CThingPhysical const>',
                      'std::operator==<CThingPhysical const>', 'operator==<CThing const>'):
            self.assertFalse(reloc_identity.label_agrees(symbol, wrong))
        for other in ('$$CCV', '$$CDV', '$$CBPAV', '$$CBABV'):
            self.assertEqual(function_template_name(symbol.replace('$$CBV', other, 1)), '')

    def test_equality_operator_template(self):
        symbol = '??$?8GV?$char_traits@G@std@@V?$allocator@G@1@@std@@YA_NABV?$basic_string@GV?$char_traits@G@std@@V?$allocator@G@2@@0@PBG@Z'
        label = 'std::operator==<unsigned short,std::char_traits<unsigned short>,std::allocator<unsigned short> >'
        self.assertTrue(reloc_identity.label_agrees(symbol, label))
        for old, new in [('std::operator', 'other::operator'), ('==', '!='), ('short', 'int'),
                         ('char_traits', 'other_traits'), ('allocator', 'other_allocator')]:
            self.assertFalse(reloc_identity.label_agrees(symbol, label.replace(old, new, 1)))
        self.assertFalse(reloc_identity.label_agrees(symbol.replace('@1@@', '@9@@'), label))

    def test_inequality_operator_template(self):
        from msvc_demangle import function_template_name
        symbol = '??$?9VCThing@@@@YI_NPBVCBaseObject@@ABV?$CIntelligentPointer@VCThing@@@@@Z'
        self.assertEqual(function_template_name(symbol), 'operator!=<CThing>')
        self.assertTrue(reloc_identity.label_agrees(symbol, 'operator!=<CThing>'))
        for label in ('operator==<CThing>', 'std::operator!=<CThing>',
                      'operator!=<CThing const>', 'operator!=<CThingPhysical>'):
            with self.subTest(label=label):
                self.assertFalse(reloc_identity.label_agrees(symbol, label))

    def test_standin_owner_is_still_a_failure(self):
        symbol = '?_M_insert_overflow@?$vector@VCOptimisedBone@QuadricOptimiserInternals@@V?$allocator@VCOptimisedBone@QuadricOptimiserInternals@@@std@@@std@@IAEXPAVCOptimisedBone@QuadricOptimiserInternals@@ABV34@ABU__false_type@2@I_N@Z'
        self.assertFalse(reloc_identity.label_agrees(symbol, 'STL::Vector16_string16::InsertGrow_00ad5f80'))

    def test_const_primitive_inside_navigation_iterator(self):
        symbol = '??$__find_if@U?$_Rb_tree_iterator@U?$pair@$$CBMPBVCANavQuadTreeNode@@@std@@U?$_Nonconst_traits@U?$pair@$$CBMPBVCANavQuadTreeNode@@@std@@@2@@std@@V?$value_equals@MPBVCANavQuadTreeNode@@@@@std@@YI?AU?$_Rb_tree_iterator@U?$pair@$$CBMPBVCANavQuadTreeNode@@@std@@U?$_Nonconst_traits@U?$pair@$$CBMPBVCANavQuadTreeNode@@@std@@@2@@0@U10@0V?$value_equals@MPBVCANavQuadTreeNode@@@@ABUinput_iterator_tag@0@@Z'
        label = 'std::__find_if<std::_Rb_tree_iterator<std::pair<float const,CANavQuadTreeNode const *>,std::_Nonconst_traits<std::pair<float const,CANavQuadTreeNode const *>>>,value_equals<float,CANavQuadTreeNode const *>>'
        self.assertTrue(reloc_identity.label_agrees(symbol, label))
        from standin_leaf import standin
        self.assertIsNone(standin(symbol, label))
        self.assertIsNone(standin(symbol, label.replace('float const,', 'float const , ')))
        for wrong in (label.replace('float const', 'float'), label.replace('_Nonconst_traits', '_Const_traits'),
                      label.replace('std::__find_if', 'other::__find_if'), label.replace('CANavQuadTreeNode', 'CA NavQuadTreeNode')):
            self.assertIsNotNone(standin(symbol, wrong))
        self.assertFalse(reloc_identity.label_agrees(symbol, label.replace('float const', 'float')))
        self.assertFalse(reloc_identity.label_agrees(symbol, label.replace('_Nonconst_traits', '_Const_traits')))
        # MSVC's extended volatile and compound CV encodings still require their own grammar.
        for unsupported in ('$$CCM', '$$CDM', '$$CBPAH'):
            self.assertFalse(reloc_identity.label_agrees(symbol.replace('$$CBM', unsupported), label))

if __name__ == '__main__':
    unittest.main()
