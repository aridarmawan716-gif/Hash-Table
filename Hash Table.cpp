#include <iostream>
#include <string>
using namespace std;

const int TABLE_SIZE = 127;

// Struktur untuk setiap entri dalam Hash Table
struct HashEntry {
    string value;
    HashEntry *next;

    HashEntry(string v) {
        value = v;
        next = NULL;
    }
};

class HashMap {
private:
    HashEntry **table;

public:
    // Constructor sesuai gambar
    HashMap() {
        table = new HashEntry*[TABLE_SIZE];
        for (int k = 0; k < TABLE_SIZE; k++) {
            table[k] = NULL;
        }
    }

    // 1. Fungsi Hash: Mengubah string menjadi indeks angka
    int HashFunc(string value) {
        int hash = 0;
        for (char ch : value) {
            hash += ch; // Menjumlahkan nilai ASCII karakter
        }
        return hash % TABLE_SIZE; // Memastikan indeks tetap di rentang 0-126
    }

    // 2. Fungsi Insert: Menambah data
    void Insert(string value) {
        int hash = HashFunc(value);
        HashEntry *newEntry = new HashEntry(value);

        // Jika slot kosong, isi langsung
        if (table[hash] == NULL) {
            table[hash] = newEntry;
        } else {
            // Jika terjadi tabrakan (collision), tambahkan ke depan Linked List
            newEntry->next = table[hash];
            table[hash] = newEntry;
        }
    }

    // 3. Fungsi Search: Mencari data
    HashEntry* Search(string value) {
        int hash = HashFunc(value);
        HashEntry *entry = table[hash];

        while (entry != NULL) {
            if (entry->value == value) return entry;
            entry = entry->next;
        }
        return NULL;
    }

    // 4. Fungsi Remove: Menghapus data
    void Remove(string value) {
        int hash = HashFunc(value);
        HashEntry *entry = table[hash];
        HashEntry *prev = NULL;

        while (entry != NULL && entry->value != value) {
            prev = entry;
            entry = entry->next;
        }

        if (entry == NULL) return; // Tidak ditemukan

        if (prev == NULL) {
            table[hash] = entry->next;
        } else {
            prev->next = entry->next;
        }
        delete entry;
        cout << "Data '" << value << "' dihapus." << endl;
    }

    // Destructor untuk membersihkan memori
    ~HashMap() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            HashEntry *entry = table[i];
            while (entry != NULL) {
                HashEntry *prev = entry;
                entry = entry->next;
                delete prev;
            }
        }
        delete[] table;
    }
};

int main() {
    HashMap map;

    map.Insert("Gemini");
    map.Insert("C++");
    map.Insert("Data Structure");

    string cari = "C++";
    if (map.Search(cari)) {
        cout << "Data '" << cari << "' ditemukan di Hash Table." << endl;
    } else {
        cout << "Data tidak ditemukan." << endl;
    }

    map.Remove("C++");

    return 0;
}
