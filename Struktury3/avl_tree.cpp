#include "avl_tree.hpp"
#include <algorithm> // Dla std::max
#include <stdexcept> // Dla std::out_of_range
#include <iostream>  // Dla strumienia std::cout

// Konstruktor wêz³a
AVLTree::Node::Node(int k, int v)
    : key(k), value(v), left(nullptr), right(nullptr), height(1) {
    // Inicjalizacja wêz³a z podanym kluczem i wartoœci¹
    // Wysokoœæ pocz¹tkowo 1 (liœæ)
}

// Konstruktor drzewa - tworzy puste drzewo
AVLTree::AVLTree() : root(nullptr) {}

// Destruktor - zwalnia ca³¹ pamiêæ rekurencyjnie
AVLTree::~AVLTree() { clear(root); }

// Zwraca wysokoœæ poddrzewa (dla nullptr zwraca 0)
int AVLTree::height(Node* node) {
    return node ? node->height : 0;
}

// Oblicza wspó³czynnik balansu (ró¿nica wysokoœci lewego i prawego poddrzewa)
int AVLTree::balanceFactor(Node* node) {
    return node ? height(node->left) - height(node->right) : 0;
}

// Aktualizuje wysokoœæ wêz³a na podstawie dzieci
void AVLTree::updateHeight(Node* node) {
    if (node) {
        node->height = 1 + std::max(height(node->left), height(node->right));
    }
}

// Rotacja w prawo (do balansowania drzewa)
AVLTree::Node* AVLTree::rotateRight(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    // Przepinanie wskaŸników
    x->right = y;
    y->left = T2;

    // Aktualizacja wysokoœci (najpierw y, potem x bo y jest teraz dzieckiem x)
    updateHeight(y);
    updateHeight(x);

    return x;  // Nowy korzeñ poddrzewa
}

// Rotacja w lewo (symetryczna do rotateRight)
AVLTree::Node* AVLTree::rotateLeft(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    updateHeight(x);
    updateHeight(y);

    return y;
}

// Balansuje poddrzewo zakorzenione w node
AVLTree::Node* AVLTree::balance(Node* node) {
    if (!node) return nullptr;

    updateHeight(node);
    int bf = balanceFactor(node);

    // Przypadek lewo-lewy
    if (bf > 1) {
        if (balanceFactor(node->left) < 0) {  // Przypadek lewo-prawy
            node->left = rotateLeft(node->left);
        }
        return rotateRight(node);
    }

    // Przypadek prawo-prawy
    if (bf < -1) {
        if (balanceFactor(node->right) > 0) {  // Przypadek prawo-lewy
            node->right = rotateRight(node->right);
        }
        return rotateLeft(node);
    }

    return node;  // Drzewo ju¿ zbalansowane
}

AVLTree::Node* AVLTree::insert(Node* node, int key, int value) {
    if (!node) return new Node(key, value);  // Znaleziono miejsce - tworzymy nowy wêze³

    // Standardowe wstawianie BST
    if (key < node->key) {
        node->left = insert(node->left, key, value);
    }
    else if (key > node->key) {
        node->right = insert(node->right, key, value);
    }
    else {
        node->value = value;  // Klucz istnieje - aktualizacja wartoœci
        return node;
    }

    return balance(node);  // Balansowanie po wstawieniu
}

// Znajduje wêze³ z minimalnym kluczem w poddrzewie
AVLTree::Node* AVLTree::findMin(Node* node) {
    while (node && node->left) {
        node = node->left;
    }
    return node;
}

// Rekurencyjne usuwanie wêz³a
AVLTree::Node* AVLTree::remove(Node* node, int key) {
    if (!node) return nullptr;  // Klucz nie znaleziony

    // Wyszukiwanie wêz³a do usuniêcia
    if (key < node->key) {
        node->left = remove(node->left, key);
    }
    else if (key > node->key) {
        node->right = remove(node->right, key);
    }
    else {
        // Znaleziono wêze³ do usuniêcia
        if (!node->left || !node->right) {
            // Przypadek z jednym dzieckiem lub liœæ
            Node* temp = node->left ? node->left : node->right;
            if (!temp) {
                // Brak dzieci - usuwamy wêze³
                temp = node;
                node = nullptr;
            }
            else {
                // Jedno dziecko - przepinamy
                *node = *temp;  // Kopiujemy dane dziecka
            }
            delete temp;
        }
        else {
            // Dwoje dzieci - znajdujemy nastêpnik (min w prawym poddrzewie)
            Node* temp = findMin(node->right);
            node->key = temp->key;    // Kopiujemy klucz
            node->value = temp->value; // Kopiujemy wartoœæ
            node->right = remove(node->right, temp->key); // Usuwamy nastêpnika
        }
    }

    return balance(node);  // Balansowanie po usuniêciu
}

// Rekurencyjne sprawdzanie obecnoœci klucza
bool AVLTree::contains(Node* node, int key) const {
    if (!node) return false;
    if (key < node->key) return contains(node->left, key);
    if (key > node->key) return contains(node->right, key);
    return true;
}

// Rekurencyjne pobieranie wartoœci
int AVLTree::get(Node* node, int key) const {
    if (!node) throw std::out_of_range("Key not found");
    if (key < node->key) return get(node->left, key);
    if (key > node->key) return get(node->right, key);
    return node->value;
}

// Rekurencyjne czyszczenie drzewa
void AVLTree::clear(Node* node) {
    if (node) {
        clear(node->left);
        clear(node->right);
        delete node;
    }
}

// Metoda pomocnicza AVLTree - przechodzenie inorder
void AVLTree::inOrderTraversal(Node* node, std::vector<std::pair<int, int>>& result) const {
    if (!node) return; // Warunek stopu rekurencji

    inOrderTraversal(node->left, result); // Lewe poddrzewo
    result.emplace_back(node->key, node->value); // Zapisanie pary
    inOrderTraversal(node->right, result); // Prawe poddrzewo
}

// Eksport wszystkich elementów drzewa jako posortowanej listy
std::vector<std::pair<int, int>> AVLTree::exportAll() const {
    std::vector<std::pair<int, int>> result;
    inOrderTraversal(root, result); // Wype³nienie wektora
    return result;
}

void AVLTree::insert(int key, int value) {
    root = insert(root, key, value);
}

void AVLTree::remove(int key) {
    root = remove(root, key);
}

bool AVLTree::contains(int key) const {
    return contains(root, key);
}

int AVLTree::get(int key) const {
    return get(root, key);
}

bool AVLTree::isEmpty() const {
    return root == nullptr;
}

void AVLTree::printTree() {
    if (root == nullptr) {
        std::cout << " EMPTY";
        return;
    }
    printTreeHelper(root, 0);
}

void AVLTree::printTreeHelper(Node* node, int space) {
    if (node == nullptr) return;

    space += 6;

    printTreeHelper(node->right, space);

    std::cout << std::endl;
    for (int i = 6; i < space; i++) std::cout << " ";
    std::cout << "(" << node->key << "->" << node->value << ") [H:" << node->height << "]\n";

    printTreeHelper(node->left, space);
}