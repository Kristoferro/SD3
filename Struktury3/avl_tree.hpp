#ifndef AVL_TREE_HPP  // Zabezpieczenie przed wielokrotnym do³¹czaniem pliku
#define AVL_TREE_HPP

#include <vector>  // Do wykorzystania w metodzie exportAll()

// Klasa implementuj¹ca samobalansuj¹ce siê drzewo AVL
class AVLTree {
private:
    // Struktura wewnêtrzna reprezentuj¹ca wêze³ drzewa
    struct Node {
        int key;        // Klucz wêz³a
        int value;      // Przechowywana wartoœæ
        Node* left;     // WskaŸnik na lewe dziecko
        Node* right;    // WskaŸnik na prawe dziecko
        int height;     // Wysokoœæ poddrzewa zakorzenionego w tym wêŸle

        // Konstruktor wêz³a
        Node(int k, int v);
    };

    Node* root;  // Korzeñ drzewa AVL

    // Metody prywatne - pomocnicze operacje na drzewie:

    // Zwraca wysokoœæ poddrzewa (nullptr ma wysokoœæ 0)
    int height(Node* node);

    // Oblicza wspó³czynnik balansu wêz³a (ró¿nica wysokoœci poddrzew)
    int balanceFactor(Node* node);

    // Aktualizuje wysokoœæ wêz³a na podstawie wysokoœci dzieci
    void updateHeight(Node* node);

    // Rotacja w prawo (do przywrócenia balansu)
    Node* rotateRight(Node* y);

    // Rotacja w lewo (do przywrócenia balansu)
    Node* rotateLeft(Node* x);

    // Balansuje poddrzewo zakorzenione w node
    Node* balance(Node* node);

    // Wstawia nowy wêze³ (rekurencyjnie)
    Node* insert(Node* node, int key, int value);

    // Znajduje wêze³ z minimalnym kluczem w poddrzewie
    Node* findMin(Node* node);

    // Usuwa wêze³ o podanym kluczu (rekurencyjnie)
    Node* remove(Node* node, int key);

    // Sprawdza czy klucz istnieje w poddrzewie
    bool contains(Node* node, int key) const;

    // Pobiera wartoœæ dla klucza z poddrzewa
    int get(Node* node, int key) const;

    // Usuwa wszystkie wêz³y z poddrzewa (rekurencyjnie)
    void clear(Node* node);

    // Przechodzi drzewo w porz¹dku in-order i zapisuje pary (klucz, wartoœæ) do wektora
    void inOrderTraversal(Node* node, std::vector<std::pair<int, int>>& result) const;

    // Rekurencyjna metoda pomocnicza do rysowania struktury drzewa
    void printTreeHelper(Node* node, int space);

public:
    AVLTree();  // Konstruktor - inicjalizuje puste drzewo
    ~AVLTree(); // Destruktor - zwalnia pamiêæ

    // Wstawia now¹ parê klucz-wartoœæ do drzewa
    void insert(int key, int value);

    // Usuwa wêze³ o podanym kluczu
    void remove(int key);

    // Sprawdza czy drzewo zawiera podany klucz
    bool contains(int key) const;

    // Zwraca wartoœæ powi¹zan¹ z kluczem
    int get(int key) const;

    // Sprawdza czy drzewo jest puste
    bool isEmpty() const;

    // Eksportuje wszystkie pary klucz-wartoœæ do wektora w porz¹dku posortowanym
    std::vector<std::pair<int, int>> exportAll() const;

    // Wyœwietla strukturê drzewa AVL
    void printTree();
};

#endif // AVL_TREE_HPP