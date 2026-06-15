#include "open_addressing_hash_table.hpp"
#include <stdexcept>  // Do obs³ugi wyj¹tków
#include <iostream>   // Do obs³ugi strumienia wyjœciowego std::cout

// Konstruktor - inicjalizuje tablicê o podanej pojemnoœci
OpenAddressingHashTable::OpenAddressingHashTable(size_t initialCapacity)
    : capacity(initialCapacity), size(0) {
    table = new Entry[capacity];
    // Inicjalizacja wszystkich pozycji jako EMPTY
    for (size_t i = 0; i < capacity; ++i) {
        table[i].state = EMPTY;
    }
}

// Destruktor - zwalnia pamiêæ zajmowan¹ przez tablicê
OpenAddressingHashTable::~OpenAddressingHashTable() {
    delete[] table;
}

// Podstawowa funkcja mieszaj¹ca
size_t OpenAddressingHashTable::hash1(int key) const {
    return key % capacity;  // Proste modulo z pojemnoœci¹
}

// Funkcja mieszaj¹ca z próbkowaniem (dla rozwi¹zywania kolizji)
size_t OpenAddressingHashTable::hash(int key, size_t attempt) const {
    // Liniowe próbkowanie: h(k, i) = (h1(k) + i) % capacity
    return (hash1(key) + attempt) % capacity;
}

// Funkcja zmieniaj¹ca rozmiar tablicy (rehash)
void OpenAddressingHashTable::resizeTable() {
    size_t newCapacity = capacity * 2;  // Podwajamy pojemnoœæ
    Entry* newTable = new Entry[newCapacity];  // Nowa tablica

    // Inicjalizacja nowej tablicy
    for (size_t i = 0; i < newCapacity; ++i) {
        newTable[i].state = EMPTY;
    }

    // Przenoszenie elementów do nowej tablicy
    for (size_t i = 0; i < capacity; ++i) {
        if (table[i].state == OCCUPIED) {
            size_t attempt = 0;
            size_t index = hash(table[i].key, attempt);

            // Szukanie wolnego miejsca w nowej tablicy
            while (newTable[index].state == OCCUPIED) {
                attempt++;
                index = hash(table[i].key, attempt);
            }

            // Wstawienie elementu do nowej tablicy
            newTable[index].key = table[i].key;
            newTable[index].value = table[i].value;
            newTable[index].state = OCCUPIED;
        }
    }

    delete[] table;     // Usuniêcie starej tablicy
    table = newTable;   // Ustawienie nowej tablicy
    capacity = newCapacity;  // Aktualizacja pojemnoœci
}

// Wstawianie pary klucz-wartoœæ
void OpenAddressingHashTable::insert(int key, int value) {
    // Zmieniamy warunek relokacji: uwzglêdniamy, ¿e DELETED te¿ zajmuje fizyczne miejsce w tablicy!
    if (size >= capacity * 0.5) {
        resizeTable();
    }

    size_t attempt = 0;
    size_t index = hash(key, attempt);
    int firstDeleted = -1;

    // Przeszukujemy dopóki nie znajdziemy absolutnie pustego pola (EMPTY)
    // Poniewa¿ klucz móg³ zostaæ zapisany ZA nagrobkiem DELETED
    while (table[index].state != EMPTY && attempt < capacity) {
        if (table[index].state == OCCUPIED && table[index].key == key) {
            table[index].value = value;
            return;
        }
        if (table[index].state == DELETED && firstDeleted == -1) {
            firstDeleted = static_cast<int>(index);
        }
        attempt++;
        index = hash(key, attempt);
    }

    // Jeœli znaleŸliœmy nagrobek po drodze, u¿ywamy go ponownie
    if (firstDeleted != -1) {
        index = static_cast<size_t>(firstDeleted);
    }

    table[index].key = key;
    table[index].value = value;
    table[index].state = OCCUPIED;
    size++;
}

// Usuwanie elementu z tablicy
bool OpenAddressingHashTable::remove(int key) {
    size_t attempt = 0;
    size_t index = hash(key, attempt);

    // Szukamy dopóki nie trafimy na stan EMPTY lub nie przeszukamy ca³ej tablicy
    while (table[index].state != EMPTY && attempt < capacity) {
        if (table[index].state == OCCUPIED && table[index].key == key) {
            table[index].state = DELETED; // Wstawiamy nagrobek
            size--;
            return true;
        }
        attempt++;
        index = hash(key, attempt);
    }
    return false;
}

// Sprawdzenie czy klucz istnieje w tablicy
bool OpenAddressingHashTable::contains(int key) const {
    size_t attempt = 0;
    size_t index = hash(key, attempt);

    // Przeszukiwanie tablicy
    while (table[index].state != EMPTY) {
        if (table[index].state == OCCUPIED && table[index].key == key) {
            return true;  // Znaleziono
        }
        attempt++;
        index = hash(key, attempt);
    }

    return false;  // Nie znaleziono
}

// Pobranie wartoœci dla klucza
int OpenAddressingHashTable::get(int key) const {
    size_t attempt = 0;
    size_t index = hash(key, attempt);

    // Przeszukiwanie tablicy
    while (table[index].state != EMPTY) {
        if (table[index].state == OCCUPIED && table[index].key == key) {
            return table[index].value;  // Zwrócenie wartoœci
        }
        attempt++;
        index = hash(key, attempt);
    }

    throw std::out_of_range("Key not found");  // Rzucenie wyj¹tku jeœli brak klucza
}

// Zwraca liczbê elementów w tablicy
size_t OpenAddressingHashTable::getSize() const {
    return size;
}

// Zwraca pojemnoœæ tablicy
size_t OpenAddressingHashTable::getCapacity() const {
    return capacity;
}

// Wyœwietlanie ca³ej struktury tablicy mieszaj¹cej z adresowaniem otwartym
void OpenAddressingHashTable::printTable() {
    for (size_t i = 0; i < capacity; ++i) {
        std::cout << "[" << i << "]: ";
        if (table[i].state == EMPTY) {
            std::cout << "EMPTY\n";
        }
        else if (table[i].state == DELETED) {
            std::cout << "DELETED (nagrobek)\n";
        }
        else {
            std::cout << "OCCUPIED (" << table[i].key << " -> " << table[i].value << ")\n";
        }
    }
}