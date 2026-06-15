#include "avl_hash_table.hpp"
#include <iostream>   // Do obs³ugi strumienia wyjœciowego std::cout

// Konstruktor - inicjalizuje tablicê drzew AVL o podanej pojemnoœci
AVLHashTable::AVLHashTable(size_t initialCapacity)
    : capacity(initialCapacity), size(0) {
    table = new AVLTree[capacity]; // Tworzy pust¹ tablicê drzew AVL
}

// Destruktor - zwalnia pamiêæ zajmowan¹ przez tablicê drzew
AVLHashTable::~AVLHashTable() {
    delete[] table; // Automatycznie wywo³uje destruktory drzew AVL
}

// Prosta funkcja mieszaj¹ca - modulo z pojemnoœci¹ tablicy
size_t AVLHashTable::hash(int key) const {
    return key % capacity;
}

// Funkcja zmieniaj¹ca rozmiar tablicy (rehash)
void AVLHashTable::resizeTable() {
    size_t newCapacity = capacity * 2;
    AVLTree* newTable = new AVLTree[newCapacity];

    for (size_t i = 0; i < capacity; ++i) {
        // Eksportujemy stare pary klucz-wartoœæ do wektora
        std::vector<std::pair<int, int>> elements = table[i].exportAll();

        for (const auto& [key, value] : elements) {
            size_t newIndex = static_cast<size_t>(key) % newCapacity;
            newTable[newIndex].insert(key, value); // Wstawiamy czyst¹ metod¹ insert z wywa¿aniem
        }
    }

    delete[] table;
    table = newTable;
    capacity = newCapacity;
}

// Wstawianie nowej pary klucz-wartoœæ
void AVLHashTable::insert(int key, int value) {
    // Sprawdzenie czy potrzeba zmieniæ rozmiar (load factor > 0.7)
    if (size >= capacity * 0.7) {
        resizeTable();
    }

    size_t index = hash(key); // Obliczenie indeksu
    if (!table[index].contains(key)) { // Jeœli klucz nie istnieje
        size++; // Zwiêksz licznik elementów
    }
    table[index].insert(key, value); // Wstaw do odpowiedniego drzewa
}

// Usuwanie elementu o podanym kluczu
bool AVLHashTable::remove(int key) {
    size_t index = hash(key); // Obliczenie indeksu
    if (table[index].contains(key)) { // Jeœli klucz istnieje
        table[index].remove(key); // Usuñ z drzewa
        size--; // Zmniejsz licznik elementów
        return true; // Sukces
    }
    return false; // Klucz nie istnia³
}

// Sprawdzenie obecnoœci klucza w tablicy
bool AVLHashTable::contains(int key) const {
    size_t index = hash(key); // Obliczenie indeksu
    return table[index].contains(key); // Sprawdzenie w odpowiednim drzewie
}

// Pobranie wartoœci dla danego klucza
int AVLHashTable::get(int key) const {
    size_t index = hash(key); // Obliczenie indeksu
    return table[index].get(key); // Pobranie z odpowiedniego drzewa
}

// Zwraca liczbê przechowywanych elementów
size_t AVLHashTable::getSize() const {
    return size;
}

// Zwraca aktualn¹ pojemnoœæ tablicy (liczbê kube³ków)
size_t AVLHashTable::getCapacity() const {
    return capacity;
}

// Wyœwietlanie ca³ej struktury tablicy mieszaj¹cej AVL
void AVLHashTable::printTable() {
    for (size_t i = 0; i < capacity; ++i) {
        std::cout << "====================================\n";
        std::cout << "KUBELK [" << i << "]:";
        table[i].printTree();
        std::cout << "\n";
    }
    std::cout << "====================================\n";
}