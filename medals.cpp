#include <iostream>
#include <string>
#include <regex>
#include <vector>
#include <cstddef>

namespace {
    const std::regex WORD_REGEX(R"([^ \t]+)");

    std::vector<std::string> split_into_words(const std::string &line) {
        std::vector<std::string> words;
        std::sregex_iterator end;

        for (std::sregex_iterator it(line.begin(), line.end(), WORD_REGEX);
             it != end; ++it) {
            words.push_back(it->str());
        }

        return words;
    }
}

int main() {
    std::size_t line_number = 0;
    std::string line;

    while (std::getline(std::cin, line)) {
        ++line_number;
        std::cout << line_number << " ";
        const auto words = split_into_words(line);
        for (const auto& word : words) {
            std::cout << "[" << word << "]";
        }
        std::cout << "\n";
    }
}
