#ifndef AVL_HASH_TABLE_HPP
#define AVL_HASH_TABLE_HPP

#include "avl_tree.hpp"  // Do³¹czamy implementacjê drzewa AVL
#include <cstddef>       // Dla typu size_t
#include <vector>        // Tylko do tymczasowego przenoszenia danych przy resize

// Klasa implementuj¹ca tablicê mieszaj¹c¹ z ³añcuchowaniem przy u¿yciu drzew AVL
class AVLHashTable {
private:
    AVLTree* table;      // Dynamiczna tablica drzew AVL (kube³ków)
    size_t capacity;     // Aktualna pojemnoœæ tablicy (liczba kube³ków)
    size_t size;         // Rzeczywista liczba przechowywanych elementów

    // Funkcja mieszaj¹ca - przekszta³ca klucz na indeks tablicy
    size_t hash(int key) const;

    // Funkcja zmieniaj¹ca rozmiar tablicy gdy zajêtoœæ jest zbyt du¿a
    void resizeTable();

public:
    // Konstruktor z domyœln¹ pocz¹tkow¹ pojemnoœci¹ 16 kube³ków
    AVLHashTable(size_t initialCapacity = 16);

    // Destruktor - zwalnia ca³¹ zaalokowan¹ pamiêæ
    ~AVLHashTable();

    // Wstawia now¹ parê klucz-wartoœæ (lub aktualizuje istniej¹c¹)
    void insert(int key, int value);

    // Usuwa parê klucz-wartoœæ, zwraca true jeœli operacja siê powiod³a
    bool remove(int key);

    // Sprawdza czy klucz istnieje w tablicy
    bool contains(int key) const;

    // Pobiera wartoœæ powi¹zan¹ z kluczem
    int get(int key) const;

    // Zwraca liczbê przechowywanych elementów
    size_t getSize() const;

    // Zwraca aktualn¹ pojemnoœæ tablicy (liczbê kube³ków)
    size_t getCapacity() const;

    // Wyœwietla pe³n¹ strukturê tablicy mieszaj¹cej kube³ek po kube³ku
    void printTable();
};

#endif // AVL_HASH_TABLE_HPP