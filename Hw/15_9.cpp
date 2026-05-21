#include <iostream>
#include <string>
#include <vector>

struct Move {
    int deltaX; 
    int deltaY; 

    void print() const {
        std::cout << "[" << (deltaX >= 0 ? "+" : "") << deltaX << ", " 
                  << (deltaY >= 0 ? "+" : "") << deltaY << "]";
    }
};

class Board {
private:
    int size;               
    std::string gameName;   

public:
    Board(int size, std::string gameName) : size(size), gameName(gameName) {}

    int getSize() const { return size; }
    std::string getGameName() const { return gameName; }

    void displayInfo() const {
        std::cout << "Ігрова дошка для гри: " << gameName << " (Розмір: " << size << "x" << size << ")\n";
    }
};

class Piece {
private:
    std::string name;          
    std::string game;          
    std::vector<Move> moves;   

public:
    Piece(std::string name, std::string game, std::vector<Move> moves) 
        : name(name), game(game), moves(moves) {}

    void displayInfo() const {
        std::cout << "Фігура: " << name << " (Гра: " << game << ")\n";
        std::cout << "Можливі ходи (в термінах зміщення дошки): ";
        for (const auto& m : moves) {
            m.print();
            std::cout << " ";
        }
        std::cout << "\n\n";
    }
};

int main() {
    std::setlocale(LC_ALL, "Ukrainian");

    Board chessBoard(8, "Шахи");
    chessBoard.displayInfo();

    std::vector<Move> knightMoves = {
        {1, 2}, {1, -2}, {-1, 2}, {-1, -2},
        {2, 1}, {2, -1}, {-2, 1}, {-2, -1}
    };
    
    Piece knight("Кінь", chessBoard.getGameName(), knightMoves);
    knight.displayInfo();

    Board checkersBoard(10, "Шашки міжнародні");
    checkersBoard.displayInfo();
    std::vector<Move> checkerMoves = {
        {1, 1}, {-1, 1}
    };

    Piece simpleChecker("Проста шашка", checkersBoard.getGameName(), checkerMoves);
    simpleChecker.displayInfo();

    return 0;
}