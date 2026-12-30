#pragma once

#include "Types.hpp"
#include <ostream>

enum class CheckoutStatus : bool {
    AVAILABLE,
    CHECKED_OUT
};
// kinda coupled but whatever
constexpr Str AVAILABLE_STR = "Available";
constexpr Str CHECKED_OUT_STR = "CheckedOut";

/**
 * @brief Represents a book object that can be read in from a library csv
 */
class Book {
public:
    /**
     * @brief Constructs a valid Book object
     *
     * @param title A string representation of a title (makes copy)
     * @param author A string representation of the author (makes copy)
     * @param isbn A number denoting the isbn - must be less than the max 64-bit
     * @param checkout_status An enum of AVAILABLE and CHECKED_OUT
     */
    Book(const String &title, const String &author, u64 isbn,
         CheckoutStatus checkout_status);

    /**
     * @brief Checks the overdue status of the current book
     *
     * @param current_day The current day
     *
     * @return an integer denoting how many days overdue the book is; negatives
     * means that the book is due in that many future days and not overdue
     */
    [[nodiscard]] int get_overdue_status(int current_day) const;

    /** @brief Returns a read-only view of the book's title */
    [[nodiscard]] const String &get_title() const;

    /** @brief Returns a read-only view of the book's title */
    [[nodiscard]] const String &get_author() const;

    /** @brief Returns a copy of the book's isbn */
    [[nodiscard]] u64 get_isbn() const;

    /** @brief Returns a copy of the book's checkout_status */
    [[nodiscard]] CheckoutStatus get_checkout_status() const;

    /** @brief Returns the book's checkout_day */
    [[nodiscard]] int get_checkout_day() const;

public:
    static constexpr int CHECKOUT_LENGTH = 3;

public:
    static constexpr size_t NPOS = -1;
    /**
     * @brief Locates a book's index by isbn in a books vector
     *
     * @param books The books vector to read from
     * @param isbn The isbn to locate from
     *
     * @return The index that can retrieve the book from the vector; -1 (NPOS)
     * if not found
     *
     * @note This could instead be done natively using a map/dict data structure
     */
    [[nodiscard]] static size_t get_book_index_by_isbn(const Vec<Book> &books,
                                                       u64 isbn);

    /**
     * @brief Removes a book from inputted books vector
     *
     * @param[in, out] books The books vector to remove from
     * @param isbn The isbn of the book to remove
     *
     * @return A string error denoting the success state or a message -- empty
     * string is a success
     */
    [[nodiscard]] static Error delete_book(Vec<Book> &books, u64 isbn);

public:
    /**
     * @brief Maps strings to a CheckoutStatus enum or none if it's an invalid
     * map
     */
    [[nodiscard]] static Opt<CheckoutStatus>
    str_to_checkout_status(const String &str);

private:
    String title;
    String author;
    u64 isbn;
    CheckoutStatus checkout_status;
    int checkout_day{};
};

/**
 * @brief insertion operator overload to allow printing the book to an ostream
 *
 * @param stream The ostream to print to
 * @param book The book to print
 *
 * @return The stream back out to use chain
 */
std::ostream &operator<<(std::ostream &stream, const Book &book);
