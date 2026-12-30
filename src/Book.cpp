#include "Book.hpp"
#include <algorithm>
#include <format>

Opt<CheckoutStatus> Book::str_to_checkout_status(const String &str) {
    if (str == "Available") {
        return CheckoutStatus::AVAILABLE;
    }
    if (str == "CheckedOut") {
        return CheckoutStatus::CHECKED_OUT;
    }
    return std::nullopt;
}

String checkout_status_to_string(CheckoutStatus status) {
    return status == CheckoutStatus::AVAILABLE ? "Available" : "CheckedOut";
}

Book::Book(const String &title, const String &author, u64 isbn,
           CheckoutStatus checkout_status)
    : title(title), author(author), isbn(isbn),
      checkout_status(checkout_status) {}

int Book::get_overdue_status(int current_day) const {
    int day_diff = current_day - checkout_day;
    int days_overdue = day_diff - Book::CHECKOUT_LENGTH;
    return days_overdue;
}

const String &Book::get_title() const { return title; }
const String &Book::get_author() const { return author; }
u64 Book::get_isbn() const { return isbn; }
CheckoutStatus Book::get_checkout_status() const { return checkout_status; }
int Book::get_checkout_day() const { return this->checkout_day; };

std::ostream &operator<<(std::ostream &stream, const Book &book) {
    stream << book.get_title() << ';' << book.get_author() << ';'
           << book.get_isbn() << ';'
           << checkout_status_to_string(book.get_checkout_status());
    return stream;
}

size_t Book::get_book_index_by_isbn(const Vec<Book> &books, u64 isbn) {
    auto it =
        std::find_if(books.begin(), books.end(), [isbn](const Book &book) {
            return book.get_isbn() == isbn;
        });
    if (it == books.end()) {
        return -1;
    }
    return it - books.begin();
}

Error delete_book(Vec<Book> &books, u64 isbn) {
    size_t idx = Book::get_book_index_by_isbn(books, isbn);
    if (idx == Book::NPOS) {
        return std::format("No book matches isbn {}", isbn);
    }
    if (books.at(idx).get_checkout_status() == CheckoutStatus::CHECKED_OUT) {
        return std::format("Cannot remove book with isbn {} because it is "
                           "currently checked out",
                           isbn);
    }
    books.erase(books.begin() + idx);
    return Error{};
}
