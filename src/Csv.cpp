#include "Csv.hpp"
#include "Book.hpp"
#include "Patron.hpp"
#include "Types.hpp"
#include <charconv>
#include <format>
#include <fstream>
#include <regex>
#include <set>
#include <sstream>

Vec<Book> csv::load_books(const Path &path) {
    // TODO: add hashset to error on duplicate isbns
    Vec<Book> output;
    std::ifstream csv(path);
    if (!csv.is_open()) {
        throw Vec<String>{std::format("{} could not be opened", path.string())};
    }

    String head;
    std::getline(csv, head);
    if (head != csv::JOINED_BOOK_HEADER) {
        throw Vec<String>{std::format("'{}' does not match required header {}",
                                      head, csv::JOINED_BOOK_HEADER)};
    }

    Errors errors;
    String line;
    // line numbers start at 1 for the user
    for (int line_num = 1; std::getline(csv, line); line_num++) {
        try {
            output.push_back(parse_book_line(line));
        } catch (const std::runtime_error &err) {
            errors.push_back(std::format("on line {} of {}: {} (line: {})",
                                         line_num, path.string(), err.what(), line));
        }
    }

    if (!errors.empty()) {
        throw errors;
    }
    return output;
}

Vec<Patron> csv::load_patrons(const Path &path) {
    Vec<Patron> output;
    std::ifstream csv(path);
    if (!csv.is_open()) {
        throw Vec<String>{std::format("{} could not be opened", path.string())};
    }

    String head;
    std::getline(csv, head);
    if (head != csv::JOINED_PATRON_HEADER) {
        throw Vec<String>{std::format("'{}' does not match required header {}",
                                      head, csv::JOINED_PATRON_HEADER)};
    }

    Errors errors;
    String line;
    // ids start at 001 and line numbers start at 1
    for (int running_id = 1; std::getline(csv, line); running_id++) {
        try {
            output.push_back(parse_patron_line(line, running_id));
        } catch (const std::runtime_error &err) {
            errors.push_back(std::format("on line {} of {}: {} (line: {})",
                                         running_id, path.string(), err.what(), line));
        }
    }

    return output;
}

csv::Errors csv::check_book_and_patron_coherence(const Vec<Book> &books,
                                                 const Vec<Patron> &patrons) {
    csv::Errors ret;
    std::multiset<u64> isbn_checkout_counter;
    for (const Book &book : books) {
        u64 isbn = book.get_isbn();
        if (isbn_checkout_counter.contains(isbn)) {
            ret.push_back(std::format(
                "isbn '{}' is duplicated across multiple books", isbn));
            continue;
        }
        isbn_checkout_counter.insert(isbn);
    }

    for (const Patron &patron : patrons) {
        for (u64 isbn : patron.get_current()) {
            if (!isbn_checkout_counter.contains(isbn)) {
                ret.push_back(std::format(
                    "isbn '{}' is checked out but does not exist", isbn));
            } else if (isbn_checkout_counter.count(isbn) > 1) {
                ret.push_back(std::format(
                    "isbn '{}' is checked out by multiple patrons", isbn));
            }
        }
    }

    return ret;
}

bool csv::update_library_file(const Path &path, const Vec<Book> &books) {
    std::ofstream file(path);
    if (!file.is_open()) {
        return false;
    }

    for (const Book &book : books) {
        file << book;
    }
    return true;
}

bool csv::update_patron_file(const Path &path, const Vec<Patron> &patrons) {
    std::ofstream file(path);
    if (!file.is_open()) {
        return false;
    }

    for (const Patron &patron : patrons) {
        file << patron;
    }
    return true;
}

Book csv::parse_book_line(const String &line) {
    // could be done character by character or using find but that's annoying..
    std::stringstream ss(line);

    String title;
    String author;
    u64 isbn;

    String buf;
    // essentially boils down to:
    // fscanf(ss, "%s;%s;%d;%d", title, author, &isbn, &status);

    // it'd be really nice to have a scanf that can use the string class
    // and return error values if the pattern didn't match up

    if (!std::getline(ss, title, ';')) {
        throw std::runtime_error("no ';' to end title column");
    }

    if (!std::getline(ss, author, ';')) {
        throw std::runtime_error("no ';' to end author column");
    }

    if (!std::getline(ss, buf, ';')) {
        throw std::runtime_error("no ';' to end isbn column");
    }
    // Source: https://en.cppreference.com/cpp/utility/from_chars
    // Used to learn non-exception based safe atoi conversion
    auto [ptr, err] =
        std::from_chars(buf.data(), buf.data() + buf.size(), isbn);
    if (err == std::errc::invalid_argument) {
        throw std::runtime_error(std::format(
            "isbn column: '{}' could not be parsed as an integer", buf));
    } else if (err == std::errc::result_out_of_range) {
        throw std::runtime_error(
            std::format("isbn column: '{}' out of integer range", buf));
    }

    if (!std::getline(ss, buf)) {
        throw std::runtime_error("no checkout status column");
    }
    Opt<CheckoutStatus> status = Book::str_to_checkout_status(buf);
    if (!status.has_value()) {
        throw std::runtime_error(
            std::format("could not parse status cell as a checkout "
                        "status - valid statuses: {} and {}",
                        AVAILABLE_STR, CHECKED_OUT_STR));
    }

    return Book(title, author, isbn, *status);
}

Patron csv::parse_patron_line(const String &line, int required_id) {
    // could be done character by character or using find but that's annoying..
    std::stringstream ss(line);

    // id format is PXXX
    int patron_id{};
    String name;
    String email;
    int checked_out_count{};
    // Vec<u64> current;
    double fines_owned{};

    String buf;

    if (!std::getline(ss, buf, ';')) {
        throw std::runtime_error("no ';' to end patron_id column");
    }
    // match PXXX where X is digit
    std::regex re(R"(P\d{3})");
    bool matches = std::regex_match(buf, re);
    if (!matches) {
        throw std::runtime_error(std::format(
            "{} could did not match PXXX format where XXX is some number",
            buf));
    }
    auto [ptr, err] =
        std::from_chars(buf.data() + 1, buf.data() + buf.size(), patron_id);
    if (err == std::errc::invalid_argument) {
        throw std::runtime_error(std::format(
            "{} could did not match PXXX format where XXX is some number",
            buf));
    }
    if (err == std::errc::result_out_of_range || patron_id > 999) {
        throw std::runtime_error(
            std::format("{} id is out of range (must be between 1-999)", buf));
    }
    if (patron_id != required_id) {
        throw std::runtime_error(std::format(
            "{} id does not follow consecutive order; must be P{:03}", buf,
            required_id));
    }

    if (!std::getline(ss, name, ';')) {
        throw std::runtime_error("no ';' to end name column");
    }

    if (!std::getline(ss, email, ';')) {
        throw std::runtime_error("no ';' to end email column");
    }
    // add regex to validate email?

    if (!std::getline(ss, buf, ';')) {
        throw std::runtime_error("no ';' to end checked_out_count column");
    }
    auto [ptr2, err2] =
        std::from_chars(buf.data(), buf.data() + buf.size(), checked_out_count);
    if (err2 == std::errc::invalid_argument) {
        throw std::runtime_error(
            std::format("checked_out_count column: '{}' could not "
                        "be parsed as a number",
                        buf));
    } else if (err2 == std::errc::result_out_of_range) {
        throw std::runtime_error(
            std::format("checked_out_count column: '{}' out of numeric range",
                        checked_out_count));
    }

    if (!std::getline(ss, buf, ';')) {
        throw std::runtime_error("no ';' to end current column");
    }

    Vec<u64> current;
    try {
        current = csv::vector_from_chars(buf, '|');
    } catch (const String &err) {
        throw std::runtime_error(std::format("current column: {}", err));
    }
    size_t current_size = current.size();
    if (current_size > 3) {
        throw std::runtime_error(
            std::format("current column: '{}' should only have three "
                        "books (isbns) checked out, {} were found",
                        buf, current_size));
    }
    // Potentially return an error if they don't match up to begin with?
    checked_out_count = current_size;

    if (!std::getline(ss, buf)) {
        throw std::runtime_error("no fines_owned column");
    }
    auto [ptr3, err3] =
        std::from_chars(buf.data(), buf.data() + buf.size(), fines_owned);
    if (err3 == std::errc::invalid_argument) {
        throw std::runtime_error(std::format(
            "fines_owned column: '{}' could not be parsed as a number", buf));
    } else if (err3 == std::errc::result_out_of_range) {
        throw std::runtime_error(
            std::format("fines_owned column: '{}' out of numeric range", buf));
    }

    return Patron(patron_id, name, email, checked_out_count, std::move(current),
                  fines_owned);
}

// could be generalized with template but templates with .h & .cpp is annoying
Vec<u64> csv::vector_from_chars(const String &str, char delimiter) {
    // maybe change to check if all whitespace instead of is empty?
    if (str.empty()) {
        return {};
    }
    std::stringstream ss(str);

    Vec<u64> ret;
    String buf;
    u64 num{};
    while (std::getline(ss, buf, delimiter)) {
        auto [ptr, err] =
            std::from_chars(buf.data(), buf.data() + buf.size(), num);
        if (err == std::errc::invalid_argument) {
            throw std::runtime_error(
                std::format("{} could not be parsed as a number", buf));
        } else if (err == std::errc::result_out_of_range) {
            throw std::runtime_error(
                std::format("'{}' out of numeric range", buf));
        }
        ret.push_back(num);
    }
    return ret;
}
