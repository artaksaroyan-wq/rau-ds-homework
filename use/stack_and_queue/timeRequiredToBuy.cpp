#include <iostream>
#include <vector>
#include <queue>
#include <utility>

int timeRequiredToBuy(const std::vector<int>& tickets, int k) {
    std::queue<std::pair<int, int>> q;
    for (size_t i = 0; i < tickets.size(); ++i) {
        q.push({ static_cast<int>(i), tickets[i] });
    }

    int time = 0;
    while (!q.empty()) {
        auto current = q.front();
        q.pop();

        int index = current.first;
        int remaining = current.second;

        remaining--;
        time++;

        if (index == k && remaining == 0) {
            return time;
        }

        if (remaining > 0) {
            q.push({ index, remaining });
        }
    }
    return time;
}

int main() {
    std::vector<int> tickets1 = { 2, 3, 2 };
    std::cout << timeRequiredToBuy(tickets1, 2) << '\n';  

    std::vector<int> tickets2 = { 5, 1, 1, 1 };
    std::cout << timeRequiredToBuy(tickets2, 0) << '\n';  

    return 0;
}