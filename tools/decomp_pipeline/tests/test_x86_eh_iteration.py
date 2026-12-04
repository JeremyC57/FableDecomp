import unittest
import reloc_identity as identity

class TestEhIteration(unittest.TestCase):
    def test_exact_iterator_type(self):
        ctor = "??_L@YGXPAXIHP6EX0@Z1@Z"
        dtor = "??_M@YGXPAXIHP6EX0@Z@Z"
        ctor_label = "`eh_vector_constructor_iterator'"
        dtor_label = "`eh_vector_destructor_iterator'"
        for symbol, label, other in ((ctor, ctor_label, dtor_label), (dtor, dtor_label, ctor_label)):
            with self.subTest(symbol=symbol):
                self.assertTrue(identity.label_agrees(symbol, label))
                self.assertFalse(identity.label_agrees(symbol, other))
                for change in (symbol.replace("YG", "YA"), symbol.replace("IHP", "IIP"), symbol[:-1], symbol + "Z"):
                    self.assertFalse(identity.label_agrees(change, label))
                self.assertFalse(identity.label_agrees(symbol, "Audio::" + label))
                self.assertFalse(identity.label_agrees(symbol, label.replace("_iterator", "_iter")))

if __name__ == "__main__":
    unittest.main()
