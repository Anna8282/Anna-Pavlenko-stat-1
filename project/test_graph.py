import unittest
import sys
import os

# Додаємо шлях до папки src, щоб імпортувати GraphServer
sys.path.append(os.path.join(os.path.dirname(__file__), '..', 'src'))
from graph_core import GraphServer


class TestGraphServer(unittest.TestCase):
    def setUp(self):
        """Виконується перед кожним тестом"""
        self.server = GraphServer()

    def test_generate_graph_success(self):
        """Тест успішної генерації графу"""
        result = self.server.generate_graph(5, 4, directed=True)
        self.assertTrue(result)
        self.assertEqual(self.server.graph.number_of_nodes(), 5)
        self.assertEqual(self.server.graph.number_of_edges(), 4)

    def test_generate_graph_impossible_edges(self):
        """Тест генерації з неможливою кількістю ребер"""
        result = self.server.generate_graph(3, 20, directed=True)
        self.assertFalse(result)

    def test_shortest_path(self):
        """Тест пошуку найкоротшого шляху на простому графі"""
        import networkx as nx
        self.server.graph = nx.DiGraph()
        self.server.graph.add_edge(0, 1, weight=2)
        self.server.graph.add_edge(1, 2, weight=3)

        path, length = self.server.find_shortest_path(0, 2)
        self.assertEqual(path, [0, 1, 2])
        self.assertEqual(length, 5)


if __name__ == '__main__':
    unittest.main()