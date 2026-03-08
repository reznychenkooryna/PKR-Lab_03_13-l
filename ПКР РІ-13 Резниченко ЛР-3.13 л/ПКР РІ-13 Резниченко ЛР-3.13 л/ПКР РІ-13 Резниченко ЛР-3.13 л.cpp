#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>

using namespace std;

// Структура даних про товар
struct Price {
    string productName;
    string shopName;
    double cost;
    bool isOccupied; // Прапорець: чи зайнята комірка
    bool isDeleted;  // Прапорець: чи був елемент видалений (для коректного пошуку)

    Price() : productName(""), shopName(""), cost(0.0), isOccupied(false), isDeleted(false) {}
};

// Константа розміру таблиці
const int TABLE_SIZE = 101;

// --- Підпрограми опрацювання хеш-таблиці ---

// Хеш-функція (метод Горнера для рядків)
int calculateHash(string key) {
    unsigned long hash = 0;
    for (size_t i = 0; i < key.length(); ++i) {
        hash = hash * 31 + key[i];
    }
    return hash % TABLE_SIZE;
}

// Додавання товару (Закрита адресація / Лінійне пробування)
bool insertToHash(vector<Price>& table, string product, string shop, double cost) {
    int index = calculateHash(product);
    int startIndex = index;

    do {
        // Якщо комірка вільна або містить видалений елемент
        if (!table[index].isOccupied) {
            table[index].productName = product;
            table[index].shopName = shop;
            table[index].cost = cost;
            table[index].isOccupied = true;
            table[index].isDeleted = false;
            return true;
        }
        // Якщо товар вже існує, оновлюємо дані
        if (table[index].productName == product && !table[index].isDeleted) {
            table[index].shopName = shop;
            table[index].cost = cost;
            return true;
        }
        index = (index + 1) % TABLE_SIZE; // Лінійне пробування
    } while (index != startIndex);

    return false; // Таблиця переповнена
}

// Пошук товару
int findInHash(const vector<Price>& table, string product) {
    int index = calculateHash(product);
    int startIndex = index;

    do {
        if (!table[index].isOccupied && !table[index].isDeleted) {
            return -1; // Комірка ніколи не була зайнята
        }
        if (table[index].isOccupied && table[index].productName == product) {
            return index;
        }
        index = (index + 1) % TABLE_SIZE;
    } while (index != startIndex);

    return -1;
}

// Видалення товару (Soft delete)
bool removeFromHash(vector<Price>& table, string product) {
    int index = findInHash(table, product);
    if (index != -1) {
        table[index].isOccupied = false;
        table[index].isDeleted = true;
        return true;
    }
    return false;
}

// --- Робота з файлами та вивід ---

void displayHash(const vector<Price>& table) {
    cout << "\n" << left << setw(15) << "Product" << " | " << setw(15) << "Shop" << " | " << "Price" << endl;
    cout << "-----------------------------------------------" << endl;
    for (int i = 0; i < TABLE_SIZE; ++i) {
        if (table[i].isOccupied) {
            cout << left << setw(15) << table[i].productName << " | "
                << setw(15) << table[i].shopName << " | "
                << fixed << setprecision(2) << table[i].cost << " UAH" << endl;
        }
    }
}

void saveToFile(const vector<Price>& table, string filename) {
    ofstream outFile(filename);
    if (!outFile) return;
    for (int i = 0; i < TABLE_SIZE; ++i) {
        if (table[i].isOccupied) {
            outFile << table[i].productName << "\n" << table[i].shopName << "\n" << table[i].cost << "\n";
        }
    }
    outFile.close();
    cout << "Data saved successfully." << endl;
}

void loadFromFile(vector<Price>& table, string filename) {
    ifstream inFile(filename);
    if (!inFile) return;

    // Очищення таблиці
    for (int i = 0; i < TABLE_SIZE; ++i) table[i] = Price();

    string p, s;
    double c;
    while (getline(inFile, p) && getline(inFile, s) && (inFile >> c)) {
        inFile.ignore(numeric_limits<streamsize>::max(), '\n');
        insertToHash(table, p, s, c);
    }
    inFile.close();
    cout << "Data loaded." << endl;
}

// --- Меню ---

int main() {
    vector<Price> hashTable(TABLE_SIZE);
    int choice;
    string fname, prod, shop;
    double cost;

    do {
        cout << "\n========== HASH TABLE MENU ==========" << endl;
        cout << "1. Add product\n2. View all products\n3. Find product info\n4. Remove product\n5. Save to file\n6. Load from file\n0. Exit" << endl;
        cout << "Select option: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
        case 1:
            cout << "Product: "; cin >> prod;
            cout << "Shop: "; cin >> shop;
            cout << "Cost: "; cin >> cost;
            if (!insertToHash(hashTable, prod, shop, cost)) cout << "Table overflow!" << endl;
            break;
        case 2:
            displayHash(hashTable);
            break;
        case 3:
            cout << "Search: "; cin >> prod;
            {
                int idx = findInHash(hashTable, prod);
                if (idx != -1) cout << "Found at " << hashTable[idx].shopName << " for " << hashTable[idx].cost << " UAH" << endl;
                else cout << "Not found!" << endl;
            }
            break;
        case 4:
            cout << "Remove: "; cin >> prod;
            if (removeFromHash(hashTable, prod)) cout << "Deleted." << endl;
            else cout << "Not found." << endl;
            break;
        case 5:
            cout << "Filename: "; cin >> fname;
            saveToFile(hashTable, fname);
            break;
        case 6:
            cout << "Filename: "; cin >> fname;
            loadFromFile(hashTable, fname);
            break;
        }
    } while (choice != 0);

    return 0;
}