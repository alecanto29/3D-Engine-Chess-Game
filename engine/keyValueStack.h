#pragma once

#include <iostream>
#include <stack>
#include <string>
#include <stdexcept>
#include <vector>

using namespace std;

class KeyValueStack {
public:
	void push(const int& key, int value);
	pair<int, int> pop();
	bool empty() const;
	int firstKey();
	bool decrementValue(int key);

private:
	stack<pair<int, int>> stack_;
};
