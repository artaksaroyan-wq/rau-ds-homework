#include <iostream>
#include <string>
#include <stack>

void reverseString(std::string& s) {
    std::stack<char> st;
    for (char ch : s) {
        st.push(ch);
    }
    for (size_t i = 0; i < s.length(); ++i) {
        s[i] = st.top();
        st.pop();
    }
}

int main() {
    std::string s = "Hello";
    reverseString(s);
    std::cout << s << '\n';
    return 0;
}