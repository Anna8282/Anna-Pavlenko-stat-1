import networkx as nx
import random
import matplotlib.pyplot as plt
import pandas as pd
import xml.etree.ElementTree as ET
import os


class GraphServer:
    def __init__(self):
        self.graph = None

    def generate_graph(self, nodes, edges, directed=True):
        """Генерує випадковий зважений граф"""
        if nodes <= 0 or edges < 0:
            return False
        max_edges = nodes * (nodes - 1) if directed else (nodes * (nodes - 1)) // 2
        if edges > max_edges:
            print(f" Помилка: Для {nodes} вершин максимальна кількість ребер: {max_edges}")
            return False

        if directed:
            self.graph = nx.gnm_random_graph(nodes, edges, directed=True)
        else:
            self.graph = nx.gnm_random_graph(nodes, edges, directed=False)

        # Додаємо випадкові ваги ребрам
        for (u, v) in self.graph.edges():
            self.graph.edges[u, v]['weight'] = random.randint(1, 10)

        self.print_to_console()
        return True

    def load_from_excel(self, file_path="graph.xlsx"):
        """Завантажує граф із файлу Excel"""
        if not os.path.exists(file_path):
            return False
        try:
            df = pd.read_excel(file_path)
            if not all(col in df.columns for col in ["From", "To", "Weight"]):
                return False

            self.graph = nx.DiGraph()
            for _, row in df.iterrows():
                self.graph.add_edge(int(row["From"]), int(row["To"]), weight=int(row["Weight"]))

            self.print_to_console()
            return True
        except Exception:
            return False

    def print_to_console(self):
        """Виведення графу в консоль (Вимога ТЗ)"""
        if self.graph is None: return
        print("\n--- Поточний граф у консолі (Список ребер) ---")
        for u, v, d in self.graph.edges(data=True):
            print(f"Вершина {u} -> Вершина {v} (Вага: {d['weight']})")

    def visualize(self):
        """МАЛЮВАННЯ ГРАФУ НА ЕКРАНІ"""
        if self.graph is None:
            print(" Спочатку згенеруйте або завантажте граф!")
            return

        pos = nx.spring_layout(self.graph)  # Змінено на більш стабільний лейаут
        plt.figure(figsize=(8, 6))

        # Малюємо вершини та ребра
        nx.draw(self.graph, pos, with_labels=True, node_color='skyblue', node_size=700,
                arrows=self.graph.is_directed())

        # Малюємо ваги ребер
        edge_labels = nx.get_edge_attributes(self.graph, 'weight')
        nx.draw_networkx_edge_labels(self.graph, pos, edge_labels=edge_labels)

        plt.title("Візуалізація графу")
        plt.show()  # <--- Відкриває вікно з графіком

    def save_data(self):
        """Збереження в Excel та XML"""
        if self.graph is None:
            print(" Немає даних для збереження.")
            return

        # Збереження в Excel
        data = [{"From": u, "To": v, "Weight": d['weight']} for u, v, d in self.graph.edges(data=True)]
        pd.DataFrame(data).to_excel("graph.xlsx", index=False)

        # Збереження в XML
        root = ET.Element("graph")
        for u, v, d in self.graph.edges(data=True):
            ET.SubElement(root, "edge", from_node=str(u), to_node=str(v), weight=str(d['weight']))
        ET.ElementTree(root).write("graph.xml")

        print("\n Дані успішно збережено в файли: graph.xlsx та graph.xml")

    def find_shortest_path(self, start, end):
        """Пошук найкоротшого шляху (Дійкстра)"""
        if self.graph is None: return None, None
        try:
            path = nx.dijkstra_path(self.graph, start, end, weight='weight')
            length = nx.dijkstra_path_length(self.graph, start, end, weight='weight')
            return path, length
        except (nx.NetworkXNoPath, nx.NodeNotFound):
            return None, None

    def check_connectivity(self):
        """Перевірка зв'язності графу"""
        if self.graph is None:
            print(" Граф не існує.")
            return

        if self.graph.is_directed():
            is_c = nx.is_strongly_connected(self.graph)
            print(f"\n Сильна зв'язність (для орграфу): {'Так' if is_c else 'Ні'}")
        else:
            is_c = nx.is_connected(self.graph)
            print(f"\n Зв'язність (для неорієнтованого графу): {'Так' if is_c else 'Ні'}")

    def find_subgraph(self, nodes_list):
        """Виділення та показ підграфу"""
        if self.graph is None:
            print(" Граф не існує.")
            return

        existing_nodes = [n for n in nodes_list if n in self.graph]
        if not existing_nodes:
            print(" Жодної з вказаних вершин немає в графі.")
            return

        sub_g = self.graph.subgraph(existing_nodes)
        print(f"\n Знайдено підграф із вершинами: {existing_nodes}")
        print(f"Кількість ребер у підграфі: {sub_g.number_of_edges()}")

        # Візуалізація підграфу
        pos = nx.spring_layout(sub_g)
        plt.figure(figsize=(6, 4))
        nx.draw(sub_g, pos, with_labels=True, node_color='lightgreen', node_size=600, arrows=sub_g.is_directed())
        nx.draw_networkx_edge_labels(sub_g, pos, edge_labels=nx.get_edge_attributes(sub_g, 'weight'))
        plt.title("Виділений підграф")
        plt.show()