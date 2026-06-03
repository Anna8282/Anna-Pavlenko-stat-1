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
        """Генерує випадковий граф """
        if directed:
            self.graph = nx.gnm_random_graph(nodes, edges, directed=True)
        else:
            self.graph = nx.gnm_random_graph(nodes, edges, directed=False)

        for (u, v) in self.graph.edges():
            self.graph.edges[u, v]['weight'] = random.randint(1, 10)
        print(f"\n Граф успішно згенеровано ({nodes} вершин, {edges} ребер).")

    def visualize(self):
        """Малюємо граф """
        if self.graph is None: return print(" Спочатку згенеруйте граф!")
        pos = nx.kamada_kawai_layout(self.graph)
        plt.figure(figsize=(8, 6))
        nx.draw(self.graph, pos, with_labels=True, node_color='skyblue', node_size=700)
        nx.draw_networkx_edge_labels(self.graph, pos, edge_labels=nx.get_edge_attributes(self.graph, 'weight'))
        plt.title("Візуалізація графу")
        plt.show()

    def save_data(self):
        """Зберігає в Excel та XML"""
        if self.graph is None: return print(" Немає даних для збереження.")
        # Excel
        data = [{"From": u, "To": v, "Weight": d['weight']} for u, v, d in self.graph.edges(data=True)]
        pd.DataFrame(data).to_excel("graph.xlsx", index=False)
        # XML
        root = ET.Element("graph")
        for u, v, d in self.graph.edges(data=True):
            ET.SubElement(root, "edge", from_node=str(u), to_node=str(v), weight=str(d['weight']))
        ET.ElementTree(root).write("graph.xml")
        print("\n Дані збережено: graph.xlsx та graph.xml")

    def find_shortest_path(self, start, end):
        """Пошук найкоротшого шляху"""
        try:
            path = nx.dijkstra_path(self.graph, start, end, weight='weight')
            print(f"\n Шлях: {path}")
        except:
            print("\n Шляху не існує.")

    def check_connectivity(self):
        """Перевірка зв'язності"""
        is_c = nx.is_strongly_connected(self.graph) if self.graph.is_directed() else nx.is_connected(self.graph)
        print(f"\n Зв'язність: {'Так' if is_c else 'Ні'}")


def main():
    server = GraphServer()
    while True:
        print("\n--- ГЕНЕРАТОР ГРАФІВ (МЕНЮ) ---")
        print("1. Згенерувати граф")
        print("2. Візуалізувати")
        print("3. Перевірити зв'язність")
        print("4. Знайти найкоротший шлях")
        print("5. Зберегти дані (Excel/XML)")
        print("0. Вихід")
        choice = input("Виберіть дію: ")

        if choice == '1':
            n = int(input("Вершини: "));
            e = int(input("Ребра: "))
            server.generate_graph(n, e)
        elif choice == '2':
            server.visualize()
        elif choice == '3':
            server.check_connectivity()
        elif choice == '4':
            u = int(input("З: "));
            v = int(input("До: "))
            server.find_shortest_path(u, v)
        elif choice == '5':
            server.save_data()
        elif choice == '0':
            break
        else:
            print(" Помилка введення!")


if __name__ == "__main__":
    main()