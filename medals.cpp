/*
Autor: Bartosz Ogórkiewicz
Program liczy statystyki zdobytych medali. Wczytuje linie z medalem,
rokiem oraz nazwą zawodów, a na linie zaczynające się od pytajnika odpowiada
liczbą zapamiętanych medali, które pasują do podanych kryteriów.
*/

#include <cstddef>
#include <cstdint>

#include <iostream>
#include <regex>
#include <string>

#include <unordered_map>
#include <vector>

#include <optional>
#include <span>
#include <tuple>

namespace {
    // Rodzaj pojedynczego słowa w linii
    enum class WordKind {
        MEDAL,
        YEAR,
        LETTERS,
        QUESTION_MARK,
        INVALID
    };

    // Medal, rok oraz nazwa zawodów. Kryterium, którego nie podano, ma wartość
    // odpowiednio NO_MEDAL, NO_YEAR albo NO_COMPETITION
    using Criteria = std::tuple<std::int32_t, std::int32_t, std::string>;
    // Dla każdej kombinacji kryteriów liczba medali, które do niej pasują
    using MedalCounts = std::unordered_map<std::string, std::size_t>;

    // Wartości oznaczające brak kryterium. Takich wartości nie da się wczytać
    // z wejścia, więc są jednoznaczne
    constexpr std::int32_t NO_MEDAL = 0;
    constexpr std::int32_t NO_YEAR = 0;
    const std::string NO_COMPETITION;

    // Bity maski mówią, które kryteria medalu zostawiamy, a które
    // zamieniamy na wartość oznaczającą brak
    constexpr std::uint32_t MEDAL_BIT = 1 << 0;
    constexpr std::uint32_t YEAR_BIT = 1 << 1;
    constexpr std::uint32_t COMPETITION_BIT = 1 << 2;
    constexpr std::uint32_t COMBINATIONS_COUNT = 1 << 3;

    const std::string ERROR_MESSAGE = "ERROR";

    // Słowa oddzielają tylko spacje i tabulatory
    const std::regex WORD_REGEX(R"([^ \t]+)");
    const std::regex MEDAL_REGEX(R"([123])");
    const std::regex QUESTION_MARK_REGEX(R"(\?)");
    const std::regex LETTERS_REGEX(R"([a-zA-Z]+)");
    // Rok od 1800 do 59999 bez zer wiodących. Przedział jest rozbity na trzy
    // części: 1800-1999, 2000-9999 i 10000-59999
    const std::regex YEAR_REGEX(R"(1[89]\d{2}|[2-9]\d{3}|[1-5]\d{4})");

    // Funkcja dzieli linię na słowa
    std::vector<std::string> split_into_words(const std::string& line) {
        std::vector<std::string> words;
        std::sregex_iterator end;

        for (std::sregex_iterator it(line.begin(), line.end(), WORD_REGEX);
             it != end; ++it) {
            words.push_back(it->str());
        }

        return words;
    }

    // Funkcja sprawdza, jakiego rodzaju jest słowo
    WordKind classify_word(const std::string& word) {
        if (std::regex_match(word, LETTERS_REGEX)) {
            return WordKind::LETTERS;
        }
        if (std::regex_match(word, YEAR_REGEX)) {
            return WordKind::YEAR;
        }
        if (std::regex_match(word, MEDAL_REGEX)) {
            return WordKind::MEDAL;
        }
        if (std::regex_match(word, QUESTION_MARK_REGEX)) {
            return WordKind::QUESTION_MARK;
        }

        return WordKind::INVALID;
    }

    // Funkcja odczytuje kryteria ze słów linii, już bez pytajnika na początku.
    // Zwraca std::nullopt, jeśli któreś słowo jest niepoprawne, kryterium się
    // powtarza albo słowa nazwy zawodów nie stoją obok siebie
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
                    medal = std::stoi(word);
                    break;
                case WordKind::YEAR:
                    if (year != NO_YEAR) {
                        return std::nullopt;
                    }
                    year = std::stoi(word);
                    break;
                case WordKind::LETTERS:
                    // Nazwa zawodów musi być jednym ciągiem słów, więc jeśli
                    // poprzednie słowo do niej nie należało, linia jest błędna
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

    // Funkcja sprawdza, czy linia jest zapytaniem
    bool is_query(const std::vector<std::string>& words) {
        return !words.empty()
               && classify_word(words[0]) == WordKind::QUESTION_MARK;
    }

    // Funkcja sprawdza, czy podano wszystkie trzy kryteria. Jest to wymagane
    // przy dodawaniu medalu
    bool has_all_criteria(const Criteria& criteria) {
        const auto& [medal, year, competition] = criteria;
        return medal != NO_MEDAL
               && year != NO_YEAR
               && competition != NO_COMPETITION;
    }

    // Funkcja robi z kryteriów klucz do słownika. Używamy napisu, bo nie ma
    // gotowego hasza dla std::tuple
    std::string make_key(const Criteria& criteria) {
        const auto& [medal, year, competition] = criteria;
        return std::to_string(medal) + ' ' + std::to_string(year) + ' '
               + competition;
    }

    // Funkcja zapisuje medal. Zwiększa licznik każdej z ośmiu kombinacji
    // kryteriów, do których medal pasuje. Odpowiedź na zapytanie to wtedy
    // jeden odczyt ze słownika
    void add_medal(MedalCounts& counts, const Criteria& criteria) {
        const auto& [medal, year, competition] = criteria;
        for (std::uint32_t mask = 0; mask < COMBINATIONS_COUNT; ++mask) {
            const Criteria pattern{
                (mask & MEDAL_BIT) ? medal : NO_MEDAL,
                (mask & YEAR_BIT) ? year : NO_YEAR,
                (mask & COMPETITION_BIT) ? competition : NO_COMPETITION
            };
            ++counts[make_key(pattern)];
        }
    }

    // Funkcja zwraca liczbę medali pasujących do zapytania
    std::size_t count_matching_medals(const MedalCounts& counts,
                                      const Criteria& criteria) {
        const auto it = counts.find(make_key(criteria));
        return it == counts.end() ? 0 : it->second;
    }

    // Funkcja wypisuje informację o błędnej linii
    // na standardowe wyjście diagnostyczne
    void report_error(std::size_t line_number) {
        std::cerr << ERROR_MESSAGE << ' ' << line_number << '\n';
    }

    // Funkcja obsługuje jedną linię: dodaje medal, odpowiada na zapytanie
    // albo zgłasza błąd
    void process_line(const std::string& line, std::size_t line_number,
                      MedalCounts& medal_counts) {
        const auto words = split_into_words(line);
        const bool query = is_query(words);
        const auto criteria = query
                            ? parse_criteria(std::span(words).subspan(1))
                            : parse_criteria(words);

        if (!criteria.has_value()
            || (!query && !has_all_criteria(criteria.value()))) {
            report_error(line_number);
            return;
        }

        if (query) {
            std::cout << count_matching_medals(medal_counts,
                                               criteria.value()) << '\n';
        } else {
            add_medal(medal_counts, criteria.value());
        }
    }
}

int main() {
    std::size_t line_number = 0;
    std::string line;
    MedalCounts medal_counts;

    while (std::getline(std::cin, line)) {
        ++line_number;
        process_line(line, line_number, medal_counts);
    }

    return 0;
}
