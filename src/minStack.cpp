#include <iostream>
#include <stack>


class MinStack {
private:
std::stack<int> mainst;
std::stack<int> minst;


public:
    MinStack() {}

    void pop() {
        if (mainst.top() == minst.top()) {
            minst.pop();
        }
        mainst.pop();
    }

    void push(const int& x) {
        if (minst.empty() || x <= minst.top()) {
            minst.push(x);
        }
        mainst.push(x);
    }

    int top() {
        return mainst.top();
    }

    int getMin() {
        return minst.top();
    }

};


int main() {
    MinStack minStack;
    minStack.push(-2);
    minStack.push(0);
    minStack.push(-3);
    minStack.push(-1);
    minStack.push(1);
    std::cout << minStack.getMin() << std::endl;
    minStack.pop();
    std::cout << minStack.top() << std::endl;
}