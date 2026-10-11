#include <iostream>
#include <string>
#include <regex>
#include <vector>
#include <cstddef>

namespace {
    const std::regex WORD_REGEX(R"([^ \t]+)");
    const std::regex MEDAL_REGEX(R"([123])");
    const std::regex QUESTION_MARK_REGEX(R"([\?])");
    const std::regex LETTERS_REGEX(R"([a-zA-Z]+)");
    const std::regex YEAR_REGEX(R"(1[89]\d{2}|[2-9]\d{3}|[1-5]\d{4})");

    enum class WordKind {
        MEDAL,
        YEAR,
        LETTERS,
        QUESTION_MARK,
        INVALID
    };

    std::vector<std::string> split_into_words(const std::string& line) {
        std::vector<std::string> words;
        std::sregex_iterator end;

        for (std::sregex_iterator it(line.begin(), line.end(), WORD_REGEX);
             it != end; ++it) {
            words.push_back(it->str());
        }

        return words;
    }

    WordKind classify_word(const std::string& word) {
        if (regex_match(word, LETTERS_REGEX)) {
            return WordKind::LETTERS;
        } else if (regex_match(word, YEAR_REGEX)) {
            return WordKind::YEAR;
        } else if (regex_match(word, MEDAL_REGEX)) {
            return WordKind::MEDAL;
        } else if (regex_match(word, QUESTION_MARK_REGEX)) {
            return WordKind::QUESTION_MARK;
        } else {
            return WordKind::INVALID;
        }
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
            std::cout << "[" << word << ":" << static_cast<int>(classify_word(word)) << "]";
        }
        std::cout << "\n";
    }
}
