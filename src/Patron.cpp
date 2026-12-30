#include "Patron.hpp"
#include "Book.hpp"
#include <algorithm>
#include <format>

Patron::Patron(int patron_id, const String &name, const String &email,
               int checked_out_count, const Vec<u64> &current,
               double fines_owned)
    : current(current), name(name), email(email), fines_owned(fines_owned),
      patron_id(patron_id), checked_out_count(checked_out_count) {}

Vec<Error> Patron::check_patron_can_checkout(const Vec<Book> &books,
                                             int current_day) const {
    Vec<Error> errors;
    if (current.size() >= 3) {
        errors.push_back(std::format("{} already has {} books checked out",
                                     name, current.size()));
    }
    if (fines_owned > 0.0) {
        errors.push_back(std::format("{} has an unpaid fine balance (${:.2f}",
                                     name, fines_owned));
    }
    auto it = std::find_if(
        current.begin(), current.end(), [&books, current_day](u64 isbn) {
            return books.at(Book::get_book_index_by_isbn(books, isbn))
                       .get_overdue_status(current_day) > 0;
        });
    if (it != current.end()) {
        const Book &book = books.at(Book::get_book_index_by_isbn(books, *it));
        errors.push_back(
            std::format("{} has an overdue book ({}, {} days overdue)", name,
                        book.get_isbn(), book.get_overdue_status(current_day)));
    }
    return errors;
}

const Vec<u64> &Patron::get_current() const { return this->current; }
const String &Patron::get_name() const { return this->name; }
const String &Patron::get_email() const { return this->email; }
double Patron::get_fines_owned() const { return this->fines_owned; }
int Patron::get_patron_id() const { return this->patron_id; }
int Patron::get_checked_out_count() const { return this->checked_out_count; }

std::ostream &operator<<(std::ostream &stream, const Patron &patron) {
    String patron_id = std::format("{:03}", patron.get_patron_id());

    stream << patron_id << ';' << patron.get_name() << ';' << patron.get_email()
           << ';' << patron.get_checked_out_count() << ';';

    const Vec<u64> &current = patron.get_current();
    if (current.size() == 0) {
        stream << ';';
    } else if (current.size() == 1) {
        stream << current[0] << ';';
    } else {
        for (auto it = current.begin(); it != current.end() - 1; ++it) {
            stream << *it << '|';
        }
        stream << current.back() << ';';
    }
    // Source:
    // https://arstechnica.com/civis/threads/resetting-stream-formatting-options-in-c.533692/
    // Used to save and reset the flags of the ostream
    auto flags = stream.flags();
    stream << std::fixed << std::setprecision(2);
    stream << patron.get_fines_owned();
    stream.flags(flags);
    return stream;
}
