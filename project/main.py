import sys
import os
sys.path.append(os.path.dirname(os.path.abspath(__file__)))

from graph_core import GraphServer

def main():
    server = GraphServer()
    while True:
        print("\n--- ГЕНЕРАТОР ГРАФІВ (МЕНЮ) ---")
        print("1. Згенерувати випадковий граф")
        print("2. Завантажити граф з Excel")
        print("3. Візуалізувати поточний граф (ПОКАЗАТИ СХЕМУ)")
        print("4. Перевірити зв'язність")
        print("5. Знайти найкоротший шлях")
        print("6. Виділити та показати підграф")
        print("7. Зберегти дані (Excel/XML)")
        print("0. Вихід")
        choice = input("Виберіть дію: ")

        if choice == '1':
            n = int(input("Кількість вершин: "))
            e = int(input("Кількість ребер: "))
            d_choice = input("Граф орієнтований? (1 - Так, 0 - Ні): ")
            is_directed = True if d_choice == '1' else False
            server.generate_graph(n, e, directed=is_directed)
        elif choice == '2':
            if server.load_from_excel():
                print("Граф успішно завантажено.")
            else:
                print("Помилка завантаження файлу.")
        elif choice == '3':
            server.visualize()  # <--- ОСЬ ЦЕЙ ВИКЛИК МАЛЮЄ ГРАФ
        elif choice == '4':
            server.check_connectivity()
        elif choice == '5':
            u = int(input("Початкова вершина: "))
            v = int(input("Кінцева вершина: "))
            path, length = server.find_shortest_path(u, v)
            if path:
                print(f"Найкоротший шлях: {path}, Загальна вага: {length}")
        elif choice == '6':
            nodes_input = input("Введіть номери вершин через кому (напр. 1,2,3): ")
            try:
                nodes_list = [int(x.strip()) for x in nodes_input.split(",")]
                server.find_subgraph(nodes_list)
            except ValueError:
                print("Некоректне введення списку вершин.")
        elif choice == '7':
            server.save_data()
        elif choice == '0':
            break
        else:
            print("Помилка введення!")

if __name__ == "__main__":
    main()