#ifndef OPEN_ADDRESSING_HASH_TABLE_HPP
#define OPEN_ADDRESSING_HASH_TABLE_HPP

#include <cstddef>  // Dla typu size_t

// Klasa implementuj¹ca tablicê mieszaj¹c¹ z adresowaniem otwartym
class OpenAddressingHashTable {
private:
    // Enum okreœlaj¹cy stan pozycji w tablicy
    enum EntryState {
        EMPTY,    // Pozycja nigdy nie by³a zajêta
        OCCUPIED, // Pozycja aktualnie przechowuje parê klucz-wartoœæ
        DELETED  // Pozycja by³a zajêta, ale zosta³a usuniêta (nagrobek)
    };

    // Struktura reprezentuj¹ca pojedyncz¹ pozycjê w tablicy
    struct Entry {
        int key;         // Klucz
        int value;       // Wartoœæ
        EntryState state;// Aktualny stan pozycji
    };

    // Zmienne cz³onkowskie
    Entry* table;    // Tablica przechowuj¹ca elementy
    size_t capacity; // Aktualny rozmiar tablicy
    size_t size;     // Liczba przechowywanych elementów

    // Funkcja mieszaj¹ca (pierwszy hash)
    size_t hash1(int key) const;

    // Funkcja mieszaj¹ca z próbkowaniem (dla rozwi¹zywania kolizji)
    size_t hash(int key, size_t attempt) const;

    // Funkcja zmieniaj¹ca rozmiar tablicy
    void resizeTable();

public:
    // Konstruktor z domyœln¹ pocz¹tkow¹ pojemnoœci¹ 16
    OpenAddressingHashTable(size_t initialCapacity = 16);

    // Destruktor
    ~OpenAddressingHashTable();

    // Wstawia parê klucz-wartoœæ (aktualizuje jeœli klucz istnieje)
    void insert(int key, int value);

    // Usuwa parê klucz-wartoœæ, zwraca true jeœli uda³o siê usun¹æ
    bool remove(int key);

    // Sprawdza czy klucz istnieje w tablicy
    bool contains(int key) const;

    // Pobiera wartoœæ dla danego klucza
    int get(int key) const;

    // Zwraca liczbê elementów w tablicy
    size_t getSize() const;

    // Zwraca aktualn¹ pojemnoœæ tablicy
    size_t getCapacity() const;

    // Wyœwietla pe³n¹ strukturê tablicy mieszaj¹cej komórka po komórce
    void printTable();
};

#endif // OPEN_ADDRESSING_HASH_TABLE_HPP