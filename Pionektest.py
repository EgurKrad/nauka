import unittest
from HetPion import *


class TestujePusto(unittest.TestCase):
    def test_pusto(self):
        n = 4
        m = 5
        lista = [[0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 2, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 1, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 1, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 3],
                 [0, 0, 0, 0, 0, 0, 0, 0]]
        actual_value = pusto(n, m, lista)
        self.assertEqual(True, actual_value)

    def test_pelno(self):
        n = 6
        m = 7
        lista = [[0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 2, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 1, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 1, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 3],
                 [0, 0, 0, 0, 0, 0, 0, 0]]
        actual_value = pusto(n, m, lista)
        self.assertEqual(False, actual_value)

    def test_pusto2(self):
        n = 4
        m = 4
        lista = [[1, 1, 1, 1, 1, 1, 1, 1],
                 [1, 1, 1, 1, 1, 1, 1, 1],
                 [1, 1, 1, 1, 1, 1, 1, 1],
                 [1, 1, 1, 1, 1, 1, 1, 1],
                 [1, 1, 1, 1, 0, 1, 1, 1],
                 [1, 1, 1, 1, 1, 1, 2, 2],
                 [1, 1, 1, 1, 1, 1, 2, 3],
                 [1, 1, 1, 1, 1, 1, 2, 2]]
        actual_value = pusto(n, m, lista)
        self.assertEqual(True, actual_value)

    def test_pelno2(self):
        n = 4
        m = 4
        lista = [[1, 1, 1, 1, 1, 1, 1, 1],
                 [1, 1, 1, 1, 1, 1, 1, 1],
                 [1, 1, 1, 1, 1, 1, 1, 1],
                 [1, 1, 1, 1, 1, 1, 1, 1],
                 [1, 1, 1, 1, 1, 1, 1, 1],
                 [1, 1, 1, 1, 1, 1, 2, 2],
                 [1, 1, 1, 1, 1, 1, 2, 3],
                 [1, 1, 1, 1, 1, 1, 2, 2]]
        actual_value = pusto(n, m, lista)
        self.assertEqual(False, actual_value)


class TestujeHetmani(unittest.TestCase):
    def test0(self):
        lista = [[0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 3],
                 [0, 0, 0, 0, 0, 0, 0, 0]]
        actual_value = hetman(lista)
        self.assertEqual([], actual_value)

    def test3(self):
        lista = [[0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 2, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 1, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 1, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 3],
                 [0, 0, 0, 0, 0, 0, 0, 0]]
        actual_value = hetman(lista)
        self.assertEqual([[1, 2], [3, 5], [5, 2]], actual_value)

    def test5(self):
        lista = [[0, 0, 1, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 1, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 2],
                 [0, 0, 1, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 3],
                 [0, 0, 0, 0, 1, 0, 0, 0]]
        actual_value = hetman(lista)
        self.assertEqual([[0, 2], [3, 5], [4, 7], [5, 2], [7, 4]], actual_value)


class TestujeBije(unittest.TestCase):
    def test_pudlo(self):
        n = 5
        m = 2
        lista = [[0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 2, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 1, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 1, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 3],
                 [0, 0, 0, 0, 0, 0, 0, 0]]
        actual_value = bije(n, m, lista)
        self.assertEqual(False, actual_value)

    def test_przekatna(self):
        n = 1
        m = 2
        lista = [[0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 1, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 1, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 1, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 3],
                 [0, 0, 0, 0, 0, 0, 0, 0]]
        actual_value = bije(n, m, lista)
        self.assertEqual(True, actual_value)

    def test_przekatnainterrupted(self):
        n = 1
        m = 2
        lista = [[0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 1, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 1, 1, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 1, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 3],
                 [0, 0, 0, 0, 0, 0, 0, 0]]
        actual_value = bije(n, m, lista)
        self.assertEqual(False, actual_value)

    def test_pionowo(self):
        n = 1
        m = 7
        lista = [[1, 1, 1, 1, 1, 1, 1, 1],
                 [1, 1, 1, 1, 1, 1, 1, 1],
                 [1, 1, 1, 1, 1, 1, 1, 0],
                 [1, 1, 1, 1, 1, 1, 1, 0],
                 [1, 1, 1, 1, 1, 1, 1, 0],
                 [1, 1, 1, 1, 1, 1, 2, 0],
                 [1, 1, 1, 1, 1, 1, 2, 3],
                 [1, 1, 1, 1, 1, 1, 2, 2]]
        actual_value = bije(n, m, lista)
        self.assertEqual(True, actual_value)

    def test_pionowointerrupted(self):
        n = 1
        m = 7
        lista = [[1, 1, 1, 1, 1, 1, 1, 1],
                 [1, 1, 1, 1, 1, 1, 1, 1],
                 [1, 1, 1, 1, 1, 1, 1, 1],
                 [1, 1, 1, 1, 1, 1, 1, 1],
                 [1, 1, 1, 1, 0, 1, 1, 1],
                 [1, 1, 1, 1, 1, 1, 2, 2],
                 [1, 1, 1, 1, 1, 1, 2, 3],
                 [1, 1, 1, 1, 1, 1, 2, 2]]
        actual_value = bije(n, m, lista)
        self.assertEqual(False, actual_value)

    def test_poziomo(self):
        n = 6
        m = 1
        lista = [[0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 1, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 1, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 1, 0, 0, 0, 0, 0],
                 [0, 1, 0, 0, 0, 0, 0, 3],
                 [0, 0, 0, 0, 0, 0, 0, 0]]
        actual_value = bije(n, m, lista)
        self.assertEqual(True, actual_value)

    def test_poziomointerrupted(self):
        n = 6
        m = 1
        lista = [[0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 1, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 1, 0, 0, 0, 0, 0],
                 [0, 1, 0, 0, 1, 0, 0, 3],
                 [0, 0, 0, 0, 0, 0, 0, 0]]
        actual_value = bije(n, m, lista)
        self.assertEqual(False, actual_value)

    def test_poziomo1(self):
        n = 6
        m = 7
        lista = [[0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 1, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 1, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 1, 0, 0, 0, 0, 0],
                 [0, 3, 0, 0, 0, 0, 0, 1],
                 [0, 0, 0, 0, 0, 0, 0, 0]]
        actual_value = bije(n, m, lista)
        self.assertEqual(True, actual_value)

    def test_poziomointerrupted1(self):
        n = 6
        m = 7
        lista = [[0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 0, 0, 0, 1, 0, 0],
                 [0, 0, 0, 0, 0, 0, 0, 0],
                 [0, 0, 1, 0, 0, 0, 0, 0],
                 [0, 3, 0, 0, 1, 0, 0, 1],
                 [0, 0, 0, 0, 0, 0, 0, 0]]
        actual_value = bije(n, m, lista)
        self.assertEqual(False, actual_value)


class TestujeCheck(unittest.TestCase):
    def test_check_niktniebije(self):
        lista1 = [[1, 2], [3, 5], [5, 2]]
        lista2 = [[0, 0, 0, 0, 0, 0, 0, 0],
                  [0, 0, 1, 0, 0, 0, 0, 0],
                  [0, 0, 0, 0, 0, 0, 0, 0],
                  [0, 0, 0, 0, 0, 1, 0, 0],
                  [0, 0, 0, 0, 0, 0, 0, 0],
                  [0, 0, 1, 0, 0, 0, 0, 0],
                  [0, 0, 0, 0, 0, 0, 0, 3],
                  [0, 0, 0, 0, 0, 0, 0, 0]]
        lista3 = [[0, 0, 0, 0, 0, 0, 0, 0],
                  [0, 0, 2, 0, 0, 0, 0, 0],
                  [0, 0, 0, 0, 0, 0, 0, 0],
                  [0, 0, 0, 0, 0, 1, 0, 0],
                  [0, 0, 0, 0, 0, 0, 0, 0],
                  [0, 0, 1, 0, 0, 0, 0, 0],
                  [0, 0, 0, 0, 0, 0, 0, 3],
                  [0, 0, 0, 0, 0, 0, 0, 0]]
        actual_value = check(lista1, lista2)
        self.assertEqual((True, lista3), actual_value)

    def test_check_ktosbije(self):
        lista1 = [[1, 2], [3, 5], [5, 2]]
        lista2 = [[0, 0, 0, 0, 0, 0, 0, 0],
                  [0, 0, 1, 0, 0, 0, 0, 0],
                  [0, 0, 0, 0, 0, 0, 0, 0],
                  [0, 0, 0, 0, 0, 1, 0, 0],
                  [0, 0, 0, 0, 0, 0, 0, 0],
                  [0, 0, 1, 0, 0, 0, 0, 0],
                  [0, 0, 0, 0, 0, 0, 0, 0],
                  [0, 0, 0, 0, 0, 0, 0, 3]]
        lista3 = [[0, 0, 0, 0, 0, 0, 0, 0],
                  [0, 0, 1, 0, 0, 0, 0, 0],
                  [0, 0, 0, 0, 0, 0, 0, 0],
                  [0, 0, 0, 0, 0, 1, 0, 0],
                  [0, 0, 0, 0, 0, 0, 0, 0],
                  [0, 0, 1, 0, 0, 0, 0, 0],
                  [0, 0, 0, 0, 0, 0, 0, 0],
                  [0, 0, 0, 0, 0, 0, 0, 3]]
        actual_value = check(lista1, lista2)
        self.assertEqual((False, lista3), actual_value)

    def test_check_nowyhetmanbije(self):
        lista1 = [[1, 2], [2, 7], [3, 5], [5, 2]]
        lista2 = [[0, 0, 0, 0, 0, 0, 0, 0],
                  [0, 0, 2, 0, 0, 0, 0, 0],
                  [0, 0, 0, 0, 0, 0, 0, 1],
                  [0, 0, 0, 0, 0, 1, 0, 0],
                  [0, 0, 0, 0, 0, 0, 0, 0],
                  [0, 0, 1, 0, 0, 0, 0, 0],
                  [0, 0, 0, 0, 0, 0, 0, 3],
                  [0, 0, 0, 0, 0, 0, 0, 0]]
        lista3 = [[0, 0, 0, 0, 0, 0, 0, 0],
                  [0, 0, 2, 0, 0, 0, 0, 0],
                  [0, 0, 0, 0, 0, 0, 0, 2],
                  [0, 0, 0, 0, 0, 1, 0, 0],
                  [0, 0, 0, 0, 0, 0, 0, 0],
                  [0, 0, 1, 0, 0, 0, 0, 0],
                  [0, 0, 0, 0, 0, 0, 0, 3],
                  [0, 0, 0, 0, 0, 0, 0, 0]]
        actual_value = check(lista1, lista2)
        self.assertEqual((True, lista3), actual_value)

    def test_check_hetmanjuzniebije(self):
        lista1 = [[1, 2], [2, 7], [3, 5], [5, 2]]
        lista2 = [[0, 0, 0, 0, 0, 0, 0, 0],
                  [0, 0, 2, 0, 0, 0, 0, 0],
                  [0, 0, 0, 0, 0, 0, 0, 2],
                  [0, 0, 0, 0, 0, 2, 0, 0],
                  [0, 0, 0, 0, 0, 0, 0, 0],
                  [0, 0, 2, 0, 0, 0, 0, 0],
                  [0, 0, 0, 0, 0, 0, 0, 3],
                  [0, 0, 0, 0, 0, 0, 0, 0]]
        lista3 = [[0, 0, 0, 0, 0, 0, 0, 0],
                  [0, 0, 2, 0, 0, 0, 0, 0],
                  [0, 0, 0, 0, 0, 0, 0, 2],
                  [0, 0, 0, 0, 0, 1, 0, 0],
                  [0, 0, 0, 0, 0, 0, 0, 0],
                  [0, 0, 1, 0, 0, 0, 0, 0],
                  [0, 0, 0, 0, 0, 0, 0, 3],
                  [0, 0, 0, 0, 0, 0, 0, 0]]
        actual_value = check(lista1, lista2)
        self.assertEqual((True, lista3), actual_value)


if __name__ == '__main__':
    unittest.main()
