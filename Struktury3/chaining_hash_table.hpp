#ifndef CHAINING_HASH_TABLE_HPP  // Zabezpieczenie przed wielokrotnym do³¹czaniem
#define CHAINING_HASH_TABLE_HPP

#include <cstddef>  // Dla typu size_t

// Implementacja tablicy mieszaj¹cej z ³añcuchowaniem
class ChainingHashTable {
private:
    // Struktura wêz³a listy jednokierunkowej
    struct Node {
        int key;        // Przechowywany klucz
        int value;      // Wartoœæ powi¹zana z kluczem
        Node* next;     // WskaŸnik na nastêpny wêze³ w ³añcuchu

        // Konstruktor wêz³a
        Node(int k, int v);
    };

    // Struktura reprezentuj¹ca pojedynczy kube³ek
    struct Bucket {
        Node* head;     // WskaŸnik na pocz¹tek ³añcucha kolizji

        // Konstruktor kube³ka
        Bucket();
    };

    // Zmienne cz³onkowskie
    Bucket* table;      // Tablica kube³ków
    size_t capacity;    // Aktualna liczba kube³ków
    size_t size;        // Liczba przechowywanych elementów

    // Metody pomocnicze:

    // Funkcja mieszaj¹ca - przekszta³ca klucz na indeks tablicy
    size_t hash(int key) const;

    // Powiêksza tablicê przy zbyt du¿ym wspó³czynniku wype³nienia
    void resizeTable();

public:
    // Konstruktor z opcjonaln¹ pocz¹tkow¹ pojemnoœci¹
    ChainingHashTable(size_t initialCapacity = 16);

    // Destruktor - zwalnia pamiêæ
    ~ChainingHashTable();

    // Wstawia parê klucz-wartoœæ (aktualizuje wartoœæ jeœli klucz istnieje)
    void insert(int key, int value);

    // Usuwa parê klucz-wartoœæ, zwraca true jeœli siê powiod³o
    bool remove(int key);

    // Sprawdza obecnoœæ klucza w tablicy
    bool contains(int key) const;

    // Pobiera wartoœæ powi¹zan¹ z kluczem
    int get(int key) const;

    // Zwraca liczbê elementów w tablicy
    size_t getSize() const;

    // Zwraca aktualn¹ pojemnoœæ tablicy (liczbê kube³ków)
    size_t getCapacity() const;

    // Wyœwietla pe³n¹ strukturê tablicy mieszaj¹cej kube³ek po kube³ku
    void printTable();
};

#endif // CHAINING_HASH_TABLE_HPP