#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include <string>

#include "Dict.h"
#include "TableEntry.h"
#include "../PRA_2526_P1/ListLinked.h"

template <typename V>
class HashTable : public Dict<V> {
private:
    int n;   
    int max;
    ListLinked<TableEntry<V>>* table;

    int h(std::string key) {
        int sum = 0;
        for (size_t i = 0; i < key.size(); ++i) {
            sum += int(key.at(i));
        }
        return (max == 0) ? 0 : (sum % max);
    }

public:
    HashTable(int size) : n(0), max(size), table(nullptr) {
        if (size <= 0) {
            throw std::runtime_error("HashTable size must be > 0");
        }
        table = new ListLinked<TableEntry<V>>[max];
    }

    ~HashTable() override {
        delete[] table;
        table = nullptr;
        n = 0;
        max = 0;
    }

    int entries() override {
        return n;
    }

    int capacity() {
        return max;
    }

    void insert(std::string key, V value) override {
        int idx = h(key);
        TableEntry<V> target(key);

        int pos = -1;
        try {
            pos = table[idx].search(target); 
        } catch (const std::runtime_error&) {
            pos = -1;
        }

        if (pos != -1) { 
            throw std::runtime_error("Key '" + key + "' already exists!");
        }

        table[idx].prepend(TableEntry<V>(key, value));
        n++;
    }

    V search(std::string key) override {
        int idx = h(key);
        TableEntry<V> target(key);

        int pos = -1;
        try {
            pos = table[idx].search(target);
        } catch (const std::runtime_error&) {
            pos = -1;
        }

        if (pos == -1) {
            throw std::runtime_error("Key '" + key + "' not found!");
        }

        TableEntry<V> found = table[idx].get(pos);
        return found.value;
    }

    V remove(std::string key) override {
        int idx = h(key);
        TableEntry<V> target(key);

        int pos = -1;
        try {
            pos = table[idx].search(target);
        } catch (const std::runtime_error&) {
            pos = -1;
        }

        if (pos == -1) {
            throw std::runtime_error("Key '" + key + "' not found!");
        }

        TableEntry<V> removed = table[idx].remove(pos);
        n--;
        return removed.value;
    }

    V operator[](std::string key) {
        return search(key);
    }

    friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th) {
        out << "HashTable [entries: " << th.n << ", capacity: " << th.max << "]\n";
        out << "==============\n\n";

        for (int i = 0; i < th.max; ++i) {
            out << "== Cubeta " << i << " ==\n\n";
            out << "List => " << th.table[i] << "\n\n";
        }

        out << "==============\n";
        return out;
    }
};

#endif
