#include <iostream>
#include <chrono>
#include <random>
#include <fstream>
#include <vector>
#include <utility>
#include <string>
#include "chaining_hash_table.hpp"
#include "open_addressing_hash_table.hpp"
#include "avl_hash_table.hpp"

// Struktura pomocnicza do przechowywania wyników pomiarów w pamięci przed zapisem
struct ResultRow {
    std::string impl;
    int size;
    double avgInsert;
    double avgRemove;
};

// Funkcja pomocnicza do budowania struktury z pliku tekstowego
template<typename T>
void loadFromFile(T& hashTable, const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Blad: Nie udalo sie otworzyc pliku " << filename << std::endl;
        return;
    }
    int key, value;
    int count = 0;
    while (file >> key >> value) {
        hashTable.insert(key, value);
        count++;
    }
    file.close();
    std::cout << "Pomyslnie wczytano " << count << " par klucz-wartosc z pliku." << std::endl;
}

// Funkcja testująca wydajność z zachowaniem stałego rozmiaru struktury (efekt kasowania po każdej próbie)
void testHashTablePerformance() {
    const int MAX_KEY = 2000000;
    const std::vector<int> TEST_SIZES = { 5000, 8000, 10000, 16000, 20000, 40000, 60000, 100000 };
    const int OPERATIONS = 1000;  // Liczba operacji testowych w każdej serii
    const int REPEATS = 50;         // Liczba powtórzeń dla uśrednienia wyników

    std::vector<ResultRow> chainingResults;
    std::vector<ResultRow> openAddressingResults;
    std::vector<ResultRow> avlResults;

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> keyDist(0, MAX_KEY);
    std::uniform_int_distribution<> valueDist(0, 1000);

    for (int size : TEST_SIZES) {
        std::cout << "Mierzenie dla rozmiaru instancji: " << size << "..." << std::endl;

 
        std::vector<std::pair<int, int>> baseData;
        baseData.reserve(size);

        ChainingHashTable tempChecker(size);
        while (baseData.size() < (size_t)size) {
            int k = keyDist(gen);
            int v = valueDist(gen);
            if (!tempChecker.contains(k)) {
                tempChecker.insert(k, v);
                baseData.push_back({ k, v });
            }
        }

        // Przygotowanie paczki operacji insert (klucze unikalne, niebędące w bazie)
        std::vector<std::pair<int, int>> insertOps(OPERATIONS);
        for (int i = 0; i < OPERATIONS; ++i) {
            int k = keyDist(gen);
            while (tempChecker.contains(k)) {
                k = keyDist(gen);
            }
            insertOps[i] = { k, valueDist(gen) };
        }

        // Przygotowanie paczki operacji remove (losujemy indeksy par bezpośrednio z bazy)
        std::uniform_int_distribution<> indexDist(0, size - 1);
        std::vector<std::pair<int, int>> removeOps(OPERATIONS);
        for (int i = 0; i < OPERATIONS; ++i) {
            removeOps[i] = baseData[indexDist(gen)]; // Zapamiętujemy całą parę (klucz, wartość)
        }

        // --- 1. TEST DLA CHAINING HASH TABLE ---
        {
            double totalInsertTime = 0.0;
            double totalRemoveTime = 0.0;

            for (int r = 0; r < REPEATS; ++r) {
                ChainingHashTable ht(size / 5);
                for (const auto& pair : baseData) {
                    ht.insert(pair.first, pair.second);
                }

                // Pomiar INSERT
                for (int op = 0; op < OPERATIONS; ++op) {
                    auto start = std::chrono::high_resolution_clock::now();
                    ht.insert(insertOps[op].first, insertOps[op].second);
                    auto end = std::chrono::high_resolution_clock::now();
                    totalInsertTime += std::chrono::duration<double>(end - start).count();

                    ht.remove(insertOps[op].first);
                }

                // Pomiar REMOVE
                for (int op = 0; op < OPERATIONS; ++op) {
                    int keyToRemove = removeOps[op].first;
                    int origVal = removeOps[op].second; 

                    auto start = std::chrono::high_resolution_clock::now();
                    ht.remove(keyToRemove);
                    auto end = std::chrono::high_resolution_clock::now();
                    totalRemoveTime += std::chrono::duration<double>(end - start).count();

                    ht.insert(keyToRemove, origVal);
                }
            }
            chainingResults.push_back({ "Chaining", size, totalInsertTime / (REPEATS * OPERATIONS), totalRemoveTime / (REPEATS * OPERATIONS) });
        }

        // --- 2. TEST DLA OPEN ADDRESSING HASH TABLE ---
        {
            double totalInsertTime = 0.0;
            double totalRemoveTime = 0.0;

            for (int r = 0; r < REPEATS; ++r) {
                OpenAddressingHashTable ht(size / 5);
                for (const auto& pair : baseData) {
                    ht.insert(pair.first, pair.second);
                }

                for (int op = 0; op < OPERATIONS; ++op) {
                    auto start = std::chrono::high_resolution_clock::now();
                    ht.insert(insertOps[op].first, insertOps[op].second);
                    auto end = std::chrono::high_resolution_clock::now();
                    totalInsertTime += std::chrono::duration<double>(end - start).count();

                    ht.remove(insertOps[op].first);
                }

                for (int op = 0; op < OPERATIONS; ++op) {
                    int keyToRemove = removeOps[op].first;
                    int origVal = removeOps[op].second;

                    auto start = std::chrono::high_resolution_clock::now();
                    ht.remove(keyToRemove);
                    auto end = std::chrono::high_resolution_clock::now();
                    totalRemoveTime += std::chrono::duration<double>(end - start).count();

                    ht.insert(keyToRemove, origVal);
                }
            }
            openAddressingResults.push_back({ "OpenAddressing", size, totalInsertTime / (REPEATS * OPERATIONS), totalRemoveTime / (REPEATS * OPERATIONS) });
        }

        // --- 3. TEST DLA AVL HASH TABLE ---
        {
            double totalInsertTime = 0.0;
            double totalRemoveTime = 0.0;

            for (int r = 0; r < REPEATS; ++r) {
                AVLHashTable ht(size / 5);
                for (const auto& pair : baseData) {
                    ht.insert(pair.first, pair.second);
                }

                for (int op = 0; op < OPERATIONS; ++op) {
                    auto start = std::chrono::high_resolution_clock::now();
                    ht.insert(insertOps[op].first, insertOps[op].second);
                    auto end = std::chrono::high_resolution_clock::now();
                    totalInsertTime += std::chrono::duration<double>(end - start).count();

                    ht.remove(insertOps[op].first);
                }

                for (int op = 0; op < OPERATIONS; ++op) {
                    int keyToRemove = removeOps[op].first;
                    int origVal = removeOps[op].second;

                    auto start = std::chrono::high_resolution_clock::now();
                    ht.remove(keyToRemove);
                    auto end = std::chrono::high_resolution_clock::now();
                    totalRemoveTime += std::chrono::duration<double>(end - start).count();

                    ht.insert(keyToRemove, origVal);
                }
            }
            avlResults.push_back({ "AVL", size, totalInsertTime / (REPEATS * OPERATIONS), totalRemoveTime / (REPEATS * OPERATIONS) });
        }
    }

   
    std::ofstream output("hash_table_results.csv");
    output << "Implementation;Size;AvgInsertTime;AvgRemoveTime;;Implementation;Size;AvgInsertTime;AvgRemoveTime;;Implementation;Size;AvgInsertTime;AvgRemoveTime\n";

    for (size_t i = 0; i < TEST_SIZES.size(); ++i) {
        output << chainingResults[i].impl << ";" << chainingResults[i].size << ";" << chainingResults[i].avgInsert << ";" << chainingResults[i].avgRemove << ";;"
            << openAddressingResults[i].impl << ";" << openAddressingResults[i].size << ";" << openAddressingResults[i].avgInsert << ";" << openAddressingResults[i].avgRemove << ";;"
            << avlResults[i].impl << ";" << avlResults[i].size << ";" << avlResults[i].avgInsert << ";" << avlResults[i].avgRemove << "\n";
    }
    output.close();
    std::cout << "Testowanie zakonczone. Wyniki zapisano w hash_table_results.csv w formacie kolumnowym.\n";
}


// Menu podrzędne dla pojedynczej struktury danych
template<typename T>
void runStructureMenu(T& hashTable, const std::string& title) {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n--- MENU: " << title << " ---\n";
        std::cout << "1. Zbuduj z pliku\n";
        std::cout << "2. Dodaj pare (insert)\n";
        std::cout << "3. Usun klucz (remove)\n";
        std::cout << "4. Znajdz/Sprawdz klucz (contains)\n";
        std::cout << "5. Pobierz wartosc (get)\n";
        std::cout << "6. Utworz losowo strukture\n";
        std::cout << "7. Wyswietl statystyki rozmiaru\n";
        std::cout << "8. Wyswietl pelna strukture (podglad wnetrza)\n"; 
        std::cout << "0. Powrot do menu glownego\n";
        std::cout << "Wybor: ";
        std::cin >> choice;

        int k, v, count;
        std::string filename;

        switch (choice) {
        case 1:
            std::cout << "Podaj nazwe pliku: ";
            std::cin >> filename;
            loadFromFile(hashTable, filename);
            break;
        case 2:
            std::cout << "Podaj klucz (int) i wartosc (int): ";
            std::cin >> k >> v;
            hashTable.insert(k, v);
            std::cout << "Dodano/zaktualizowano element.\n";
            break;
        case 3:
            std::cout << "Podaj klucz do usuniecia: ";
            std::cin >> k;
            if (hashTable.remove(k)) {
                std::cout << "Element usuniety.\n";
            }
            else {
                std::cout << "Nie znaleziono takiego klucza.\n";
            }
            break;
        case 4:
            std::cout << "Podaj klucz do sprawdzenia: ";
            std::cin >> k;
            if (hashTable.contains(k)) std::cout << "Klucz istnieje w tablicy.\n";
            else std::cout << "Klucz NIE istnieje w tablicy.\n";
            break;
        case 5:
            std::cout << "Podaj klucz: ";
            std::cin >> k;
            try {
                std::cout << "Wartosc: " << hashTable.get(k) << std::endl;
            }
            catch (const std::out_of_range& e) {
                std::cout << "Blad: " << e.what() << std::endl;
            }
            break;
        case 6:
            std::cout << "Podaj wielkosc struktury do wygenerowania: ";
            std::cin >> count;
            if (count <= 0) {
                std::cout << "Blad: Wielkosc musi byc wieksza od 0.\n";
                break;
            }
            std::cout << "Generowanie elementow, prosze czekac...\n";
            for (int i = 0; i < count; ++i) {
                hashTable.insert(rand() % 2000000, rand() % 1000);
            }
            std::cout << "Wygenerowano losowa strukture.\n";
            break;
        case 7:
            std::cout << "Aktualna liczba elementow (size): " << hashTable.getSize() << std::endl;
            std::cout << "Aktualna pojemnosc tablicy (capacity): " << hashTable.getCapacity() << std::endl;
            break;
        case 8: 
            std::cout << "\nWnetrze tabeli\n";
            hashTable.printTable(); 
            std::cout << "-----------------------------------\n";
            break;
        }
    }
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));
    int mainChoice = -1;

    while (mainChoice != 0) {
        std::cout << "\n=== MINIPROJEKT 3: TABLICE MIESZAJACE ===\n";
        std::cout << "1. Tablica mieszajaca z lancuchowaniem (Lista)\n";
        std::cout << "2. Tablica mieszajaca z adresowaniem otwartym (Liniowe)\n";
        std::cout << "3. Tablica mieszajaca z lancuchowaniem (Drzewo AVL)\n";
        std::cout << "4. URUCHOM AUTOMATYCZNE POMIARY DO SPRAWOZDANIA\n";
        std::cout << "0. Wyjscie z programu\n";
        std::cout << "Wybor: ";
        std::cin >> mainChoice;

        if (mainChoice == 1) {
            ChainingHashTable ht;
            runStructureMenu(ht, "LANCUCHOWANIE (LISTA)");
        }
        else if (mainChoice == 2) {
            OpenAddressingHashTable ht;
            runStructureMenu(ht, "ADRESOWANIE OTWARTE");
        }
        else if (mainChoice == 3) {
            AVLHashTable ht;
            runStructureMenu(ht, "LANCUCHOWANIE (DRZEWO AVL)");
        }
        else if (mainChoice == 4) {
            std::cout << "\nRozpoczynanie testow wydajnosciowych. To moze chwile potrwac...\n";
            testHashTablePerformance();
        }
    }
    return 0;
}