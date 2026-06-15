#include "chaining_hash_table.hpp"
#include <stdexcept>  // Do obs³ugi wyj¹tków
#include <iostream>   // Do obs³ugi strumienia wyjœciowego std::cout

// Implementacja wêz³a listy ³añcuchuj¹cej
ChainingHashTable::Node::Node(int k, int v)
    : key(k), value(v), next(nullptr) {
    // Inicjalizacja wêz³a z podanym kluczem i wartoœci¹
    // next ustawione na nullptr - nowy wêze³ jest koñcem listy
}

// Implementacja konstruktora Bucket (wiadra)
ChainingHashTable::Bucket::Bucket() : head(nullptr) {
    // Inicjalizacja pustego wiadra (head = nullptr)
}

// Konstruktor tablicy mieszaj¹cej
ChainingHashTable::ChainingHashTable(size_t initialCapacity)
    : capacity(initialCapacity), size(0) {
    // Alokacja pamiêci na wiadra
    table = new Bucket[capacity];
    // Inicjalizacja ka¿dego wiadra (automatycznie wywo³uje konstruktor Bucket)
}

// Destruktor - zwalnia ca³¹ zaalokowan¹ pamiêæ
ChainingHashTable::~ChainingHashTable() {
    // Dla ka¿dego wiadra
    for (size_t i = 0; i < capacity; ++i) {
        Node* current = table[i].head;
        // Usuñ wszystkie wêz³y w ³añcuchu
        while (current != nullptr) {
            Node* next = current->next;  // Zapamiêtaj nastêpnik
            delete current;              // Zwolnij bie¿¹cy wêze³
            current = next;              // PrzejdŸ do nastêpnego
        }
    }
    delete[] table;  // Zwolnij tablicê wiaderek
}

// Funkcja mieszaj¹ca - przekszta³ca klucz na indeks tablicy
size_t ChainingHashTable::hash(int key) const {
    return key % capacity;  // Proste logika mieszaj¹ca - modulo z pojemnoœci
}

// Funkcja zmieniaj¹ca rozmiar tablicy (rehash)
void ChainingHashTable::resizeTable() {
    size_t newCapacity = capacity * 2;
    Bucket* newTable = new Bucket[newCapacity];

    for (size_t i = 0; i < capacity; ++i) {
        Node* current = table[i].head;
        while (current != nullptr) {
            Node* nextNode = current->next; // Zapamiêtujemy oryginalny nastêpnik

            // Obliczamy nowy indeks za pomoc¹ nowego modulo
            size_t newIndex = static_cast<size_t>(current->key) % newCapacity;

            // Wstawiamy na pocz¹tek nowej listy w nowym kube³ku
            current->next = newTable[newIndex].head;
            newTable[newIndex].head = current;

            current = nextNode; // Przechodzimy do bezpiecznie zapamiêtanego wêz³a
        }
    }

    delete[] table;
    table = newTable;
    capacity = newCapacity;
}

// Wstawianie elementu do tablicy
void ChainingHashTable::insert(int key, int value) {
    // SprawdŸ czy potrzeba zmieniæ rozmiar (load factor > 0.7)
    if (size >= capacity * 0.7) {
        resizeTable();
    }

    size_t index = hash(key);  // Oblicz indeks
    Node* current = table[index].head;

    // SprawdŸ czy klucz ju¿ istnieje
    while (current != nullptr) {
        if (current->key == key) {
            current->value = value;  // Aktualizacja wartoœci
            return;
        }
        current = current->next;
    }

    // Wstaw nowy wêze³ na pocz¹tek ³añcucha
    Node* newNode = new Node(key, value);
    newNode->next = table[index].head;
    table[index].head = newNode;
    size++;  // Zwiêksz licznik elementów
}

// Usuwanie elementu z tablicy
bool ChainingHashTable::remove(int key) {
    size_t index = hash(key);
    Node* current = table[index].head;
    Node* prev = nullptr;

    while (current != nullptr) {
        if (current->key == key) {
            if (prev) {
                prev->next = current->next;
            }
            else {
                table[index].head = current->next;
            }
            delete current;
            size--;
            return true;
        }
        prev = current;
        current = current->next;
    }
    return false;
}

// Sprawdzenie czy klucz istnieje w tablicy
bool ChainingHashTable::contains(int key) const {
    size_t index = hash(key);
    Node* current = table[index].head;

    while (current != nullptr) {
        if (current->key == key) {
            return true;  // Znaleziono
        }
        current = current->next;
    }

    return false;  // Nie znaleziono
}

// Pobranie wartoœci dla klucza
int ChainingHashTable::get(int key) const {
    size_t index = hash(key);
    Node* current = table[index].head;

    while (current != nullptr) {
        if (current->key == key) {
            return current->value;  // Zwróæ wartoœæ
        }
        current = current->next;
    }

    throw std::out_of_range("Key not found");  // Klucz nie istnieje
}

// Zwraca liczbê elementów w tablicy
size_t ChainingHashTable::getSize() const {
    return size;
}

// Zwraca pojemnoœæ tablicy (liczba wiaderek)
size_t ChainingHashTable::getCapacity() const {
    return capacity;
}

// Wyœwietlanie ca³ej struktury tablicy mieszaj¹cej z ³añcuchowaniem elementów
void ChainingHashTable::printTable() {
    for (size_t i = 0; i < capacity; ++i) {
        std::cout << "[" << i << "]: ";
        Node* current = table[i].head;
        if (current == nullptr) {
            std::cout << "EMPTY";
        }
        while (current != nullptr) {
            std::cout << "(" << current->key << " -> " << current->value << ") -> ";
            current = current->next;
        }
        std::cout << "nullptr\n";
    }
}