#include <iostream>
#include <string>
#include <cctype>

using namespace std;

//custom stack implementation
class Stack{
    private:
    int arr[50];
    int topIndex = -1; // intialize with empty

    public:
    void push(int val){
        if(topIndex < 49) arr[++topIndex] = val;  // using pre-increment(increase the topIndex first then store the value)
    }
    int pop(){
        if(topIndex >=0) return arr[topIndex--];  // using post-decrement(return the value at current topIndex first, & then decrease the index(topIndex) by 1)
        return 0;
    }
    int size(){
        return topIndex + 1;
    }
};

// simple postfix evaluator
int calculate(const string& exp){
    Stack s; 

    bool hasSpace = (exp.find(' ') != string::npos);

   for (size_t i = 0; i < exp.length(); i++) {
        if (exp[i] == ' ') continue;

        // 1. Handle Numbers
        if (isdigit(exp[i])) {
            if (hasSpace) {
                // Multi-digit parsing (Bonus)
                int num = 0;
                while (i < exp.length() && isdigit(exp[i])) {
                    num = num * 10 + (exp[i] - '0');
                    i++;
                }
                i--; // Adjust loop index
                s.push(num);
            } else {
                // Character-by-character single digit (Default)
                s.push(exp[i] - '0');
            }
        } 
        // 2. Handle Operators
        else if (exp[i] == '+' || exp[i] == '-' || exp[i] == '*' || exp[i] == '/') {
            if (s.size() < 2) {
                cout << "Error: Invalid Expression!" << endl;
                return -1;
            }
            int op2 = s.pop();
            int op1 = s.pop();
            
            if (exp[i] == '+') s.push(op1 + op2);
            else if (exp[i] == '-') s.push(op1 - op2);
            else if (exp[i] == '*') s.push(op1 * op2);
            else if (exp[i] == '/') s.push(op1 / op2);
        }
    }

    if (s.size() != 1) {
        cout << "Error: Invalid Expression!" << endl;
        return -1;
    }
    return s.pop();
}

int main() {
    // Exact test case from image
    string input = "23*54*+9-";
    
    cout << "INPUT: " << input << endl;
    cout << "OUTPUT: " << calculate(input) << endl;

    return 0;
};