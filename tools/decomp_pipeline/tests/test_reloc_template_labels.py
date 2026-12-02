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

    def test_standin_owner_is_still_a_failure(self):
        symbol = '?_M_insert_overflow@?$vector@VCOptimisedBone@QuadricOptimiserInternals@@V?$allocator@VCOptimisedBone@QuadricOptimiserInternals@@@std@@@std@@IAEXPAVCOptimisedBone@QuadricOptimiserInternals@@ABV34@ABU__false_type@2@I_N@Z'
        self.assertFalse(reloc_identity.label_agrees(symbol, 'STL::Vector16_string16::InsertGrow_00ad5f80'))

if __name__ == '__main__':
    unittest.main()
