#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <cmath>

// small epsilon to compare doubles
static const double EPS = 1e-6;

struct Node {
    double value;       // numeric value
    std::string expr;   // expression string
};

// depth-first search for 24-point solution
bool solve24(std::vector<Node> &nums, std::string &result) {
    if (nums.size() == 1) {
        if (std::fabs(nums[0].value - 24.0) < EPS) {
            result = nums[0].expr;
            return true;
        }
        return false;
    }

    const int n = static_cast<int>(nums.size());
    // try all ordered pairs (i, j), i != j
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (i == j) continue;

            // collect remaining numbers
            std::vector<Node> rest;
            rest.reserve(n - 1);
            for (int k = 0; k < n; ++k) {
                if (k != i && k != j) rest.push_back(nums[k]);
            }

            Node a = nums[i];
            Node b = nums[j];

            // lambda to try one operation result and recurse
            auto try_op = [&](double val, const std::string &expression) -> bool {
                Node c{val, expression};
                rest.push_back(c);
                std::string tmp;
                if (solve24(rest, tmp)) {
                    result = tmp;
                    return true;
                }
                rest.pop_back();
                return false;
            };

            // addition (commutative) – only do for i < j to reduce duplicates
            if (i < j) {
                if (try_op(a.value + b.value, "(" + a.expr + "+" + b.expr + ")"))
                    return true;
            }

            // subtraction a - b and b - a
            if (try_op(a.value - b.value, "(" + a.expr + "-" + b.expr + ")"))
                return true;

            if (i < j) { // avoid duplicate symmetric multiplication
                if (try_op(a.value * b.value, "(" + a.expr + "*" + b.expr + ")"))
                    return true;
            }

            // division a / b where b != 0
            if (std::fabs(b.value) > EPS) {
                if (try_op(a.value / b.value, "(" + a.expr + "/" + b.expr + ")"))
                    return true;
            }
        }
    }

    return false;
}

int main() {
    while (true) { // keep asking for input until user chooses to quit
        std::cout << "24 点求解器：请输入 4 个 1~13 的整数（用空格分隔，输入 q 退出）: ";

        std::vector<Node> nums;
        nums.reserve(4);

        // read first token, allow 'q' to quit
        std::string token;
        if (!(std::cin >> token)) {
            std::cerr << "输入错误" << std::endl;
            return 1;
        }
        if (token == "q" || token == "Q") {
            break;
        }

        int firstValue;
        try {
            firstValue = std::stoi(token);
        } catch (...) {
            std::cerr << "请输入数字或 q 退出" << std::endl;
            // clear the rest of the line and continue next round
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (firstValue < 1 || firstValue > 13) {
            std::cerr << "数字必须在 1 到 13 之间" << std::endl;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        nums.push_back(Node{static_cast<double>(firstValue), std::to_string(firstValue)});

        // read remaining 3 numbers
        bool invalid = false;
        for (int i = 1; i < 4; ++i) {
            int x;
            if (!(std::cin >> x)) {
                std::cerr << "输入错误" << std::endl;
                return 1;
            }
            if (x < 1 || x > 13) {
                std::cerr << "数字必须在 1 到 13 之间" << std::endl;
                invalid = true;
            }
            nums.push_back(Node{static_cast<double>(x), std::to_string(x)});
        }

        if (invalid) {
            // skip this round if any number is out of range
            continue;
        }

        std::string result;
        if (solve24(nums, result)) {
            std::cout << "可以得到 24，一种表达式为: " << result << std::endl;
        } else {
            std::cout << "无法用这 4 个数算出 24" << std::endl;
        }
    }

    return 0;
}

