#pragma once

#include <iostream>
#include <map>
#include <stdexcept>

class KeyValueStack {
public:
    void push(const int& id, int children_to_process);
    bool empty() const;
    int firstId() const;
    bool decrementValue(int id);
    bool getInitialized() const;
    bool setInitialized(bool init);


private:
    std::map<int, int> keyValueMap; // Map to store key-value pairs
    bool initialized = false;
};
