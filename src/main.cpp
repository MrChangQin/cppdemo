#include <bits/stdc++.h>




typedef void (*callback_t)(void*);
void printinof(void* arg) {
    std::cout << "C++17" << std::endl;
}

class Solution {  
public:
    int mySolution(callback_t cb, void *arg) {
        cb(arg);
        return 0;
    }

};


int main() {

    Solution sol;

    int n = 0;
    std::vector<int> heights;
    while (std::cin >> n) {
        if (n == 'q') {
            heights = {2 ,1 ,5 ,6 ,2 ,3};
            break;
        }
        heights.push_back(n);
    }

    std::cout << sol.mySolution(printinof, NULL) << std::endl;
    return 0;
}
