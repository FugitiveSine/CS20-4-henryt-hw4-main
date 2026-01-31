#pragma once

#include "Dictionary.hpp"
#include <utility>
#include <string>

template <typename K, typename V>
class SequentialDictionary : public Dictionary<K, V> {
private:
    std::pair<K, V> *buffer;
    int maxSize;
    int length;

public:
    SequentialDictionary(int i = 100) {
        buffer = new std::pair<K, V> [i];
        maxSize = i;
        length = 0;
    }

    ~SequentialDictionary() {
        delete [] buffer;
    }

    void clear() override {
        length = 0;
    }

    V find(const K& target) const override;
    void insert(const K& key, const V& value) override;
    void remove(const K& target) override;

    int size() const override {
        return length;
    }
};

template <typename K, typename V>
V SequentialDictionary<K,V>::find(const K& target) const {
    for (int i = 0; i < length; i++)
        if (buffer[i].first == target)
            return buffer[i].second;
    throw std::string("find error: key not found");
}

template <typename K, typename V>
void SequentialDictionary<K,V>::insert(const K& key, const V& value) {
    bool found = false;
    if (length == maxSize) {
        throw std::string("insert error: out of memory");
    }
    try {
        find(key);
        found = true;
    } catch (...) {
        found = false;
    }
    if (found) {
        throw std::string("insert error: duplicate key");
    } else {
        buffer[length++] = std::make_pair(key, value);
    }
}

template <typename K, typename V>
void SequentialDictionary<K,V>::remove(const K& target) {
    for (int i = 0; i < length; i++) {
        if (buffer[i].first == target) {
            buffer[i] = buffer[length - 1];
            length--;
            return;
        }
    }
    throw std::string("remove error: key not found");
}
