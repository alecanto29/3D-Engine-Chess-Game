#include "keyValueStack.h"

void KeyValueStack::push(const int& key, int value) {
    // If value is zero, pop the top element if stack is not empty
    if (value == 0) {
        if (!stack_.empty()) {
            stack_.pop();
        }
    }
    else {
        // Otherwise, push the key-value pair onto the stack
        stack_.emplace(key, value);
    }
}

pair<int, int> KeyValueStack::pop() {
    // Pop the top element from the stack and return it
    if (stack_.empty()) {
        throw runtime_error("Stack is empty");
    }
    auto topElement = stack_.top();
    stack_.pop();
    return topElement;
}

bool KeyValueStack::empty() const {
    // Check if the stack is empty
    return stack_.empty();
}

int KeyValueStack::firstKey() {
    // Find the first key in the stack with a positive value
    stack<pair<int, int>> tempStack;
    int result = -1;

    while (!stack_.empty()) {
        auto element = stack_.top();
        stack_.pop();
        if (element.second > 0 && result == -1) {
            result = element.first;
        }
        tempStack.push(element);
    }

    // Restore the original stack
    while (!tempStack.empty()) {
        stack_.push(tempStack.top());
        tempStack.pop();
    }

    return result;
}

bool KeyValueStack::decrementValue(int key) {
    // Decrement the value associated with the given key
    stack<pair<int, int>> tempStack;
    bool found = false;

    while (!stack_.empty()) {
        auto element = stack_.top();
        stack_.pop();
        if (element.first == key) {
            element.second--;
            found = true;
        }
        tempStack.push(element);
    }

    // Restore the original stack with updated values
    while (!tempStack.empty()) {
        auto element = tempStack.top();
        tempStack.pop();
        if (element.second != 0) {
            stack_.push(element);
        }
    }

    return found;
}
