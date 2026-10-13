#include <iostream>
#include <string>
#include <regex>
#include <vector>
#include <cstddef>
#include <tuple>
#include <cstdint>
#include <span>
#include <optional>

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

    constexpr std::int32_t NO_MEDAL = 0;
    constexpr std::int32_t NO_YEAR = 0;
    const std::string NO_COMPETITION;

    const std::string ERROR_MESSAGE = "ERROR";

    using Criteria = std::tuple<std::int32_t, std::int32_t, std::string>;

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

    std::optional<Criteria> parse_criteria(std::span<const std::string> words) {
        std::int32_t medal = NO_MEDAL;
        std::int32_t year = NO_YEAR;
        std::string competition = NO_COMPETITION;
        bool previous_was_letters = false;

        for (const auto& word : words) {
            const WordKind kind = classify_word(word);
            switch (kind) {
                case WordKind::MEDAL:
                    if (medal != NO_MEDAL) {
                        return std::nullopt;
                    }
                    medal = word[0] - '0';
                    break;
                case WordKind::YEAR:
                    if (year != NO_YEAR) {
                        return std::nullopt;
                    }
                    year = std::stoi(word);
                    break;
                case WordKind::LETTERS:
                    if (!competition.empty() && !previous_was_letters) {
                        return std::nullopt;
                    }
                    if (!competition.empty()) {
                        competition += ' ';
                    }
                    competition += word;
                    break;
                default:
                    return std::nullopt;
            }
            previous_was_letters = (kind == WordKind::LETTERS);
        }
        return Criteria{medal, year, competition};
    }

    bool is_query(const std::vector<std::string>& words) {
        return !words.empty()
                && classify_word(words[0]) == WordKind::QUESTION_MARK;
    }

    bool has_all_criteria(const Criteria& criteria) {
        const auto& [medal, year, competition] = criteria;
        return medal != NO_MEDAL
               && year != NO_YEAR
               && competition != NO_COMPETITION;
    }

    void report_error(std::size_t line_number) {
        std::cerr << ERROR_MESSAGE << ' ' << line_number << "\n";
    }

    void process_line(const std::string& line, std::size_t line_number) {
        const auto words = split_into_words(line);
        const bool query = is_query(words);
        const auto criteria = query ? parse_criteria(std::span(words).subspan(1))
                                    : parse_criteria(words);

        if (!criteria.has_value() || (!query && !has_all_criteria(*criteria))) {
            report_error(line_number);
            return;
        }

        const auto& [medal, year, competition] = *criteria;
        std::cout << (query ? "QUERY " : "ADD ") << medal << ' ' << year
                  << ' ' << competition << '\n';
    }
}

int main() {
    std::size_t line_number = 0;
    std::string line;

    while (std::getline(std::cin, line)) {
        ++line_number;
        process_line(line, line_number);
    }
}
