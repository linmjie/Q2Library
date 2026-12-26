#pragma once

#include "Book.hpp"
#include "Patron.hpp"
#include "Result.hpp"
#include "Types.hpp"

namespace csv {
constexpr Str JOINED_BOOK_HEADER = "title;author;isbn;status";
constexpr Str JOINED_PATRON_HEADER =
    "patron_id;name;email;checked_out_count;current;fines_owed";

// I don't feel like making full structs for the errors but Vec<String> is
// rather ambiguous
using Errors = Vec<String>;

/**
 * @brief Loads a library csv into a vector of books if completely successful.
 * If there are errors parsing the file, then a list of errors are returned
 *
 * @param path A Path object denoting the csv path
 *
 * @return A Result object that contains a vector of books if successful, if any
 * parsing errors are present, the Result object will instead contain a vector
 * of errors as strings
 */
[[nodiscard]] Result<Vec<Book>, Errors> load_books(const Path &path);

/**
 * @brief Loads a patron csv into a vector of patrons if completely successful.
 * If there are errors parsing the file, then a list of errors are returned
 *
 * @param path A Path object denoting the csv path
 *
 * @return A Result object that contains a vector of patrons if successful, if
 * any parsing errors are present, the Result object will instead contain a
 * vector of errors as strings
 */
[[nodiscard]] Result<Vec<Patron>, Errors> load_patrons(const Path &path);

/**
 * @brief Verifies books vector and patrons vector with each other
 *
 * @param books A vector of books; books must have unique isbn's
 * @param patrons A vector of patrons; patrons' checked out books must match
 * isbn's in books vector; books cannot be checked out by multiple patrons
 *
 * @return A vector of errors; if the vector is empty, then the books and
 * patrons logically match
 */
[[nodiscard]] Errors
check_book_and_patron_coherence(const Vec<Book> &books,
                                const Vec<Patron> &patrons);

/*
 * @brief Writes books vector onto specified csv
 *
 * @param path The path of the csv file to write to
 * @param books The books vector to write to disk
 *
 * @return Whether the write was successful
 */
bool update_library_file(const Path &path, const Vec<Book> &books);

/*
 * @brief Writes patrons vector onto specified csv
 *
 * @param path The path of the csv file to write to
 * @param patrons The patrons vector to write to disk
 *
 * @return Whether the write was successful
 */
bool update_patron_file(const Path &path, const Vec<Patron> &patrons);

/**
 * @brief Parses a single line into a Book object or a string error if there are
 * parsing errors. Lines follow the csv line format denoted in the assignment.
 *
 * @param line The line string to parse
 *
 * @return A Result object that contains a Book object if successful or a string
 * error denoting the first error on the line
 */
[[nodiscard]] Result<Book> parse_book_line(const String &line);

/**
 * @brief Parses a single line into a Patron object or a string error if there
 * are parsing errors. Lines follow the csv format denoted in the assignment.
 *
 * @param line The line string to parse
 * @param prev_id The previous id, the patron parsed in this line must then be
 * prev_id + 1
 *
 * @return A Result object that contains a Patron object if successful or a
 * string error denoting the first error on the line
 */
[[nodiscard]] Result<Patron> parse_patron_line(const String &line, int prev_id);

/**
 * @brief Ensures coherence between books and patrons vectors; books checked
 * out by patrons must be in the books vector. Books cannot be checked out by
 * more than one patron
 *
 * @param books The books vector to check
 * @param patrons the patrons vector to check
 *
 * @return A vector of errors (as strings); the vector will be empty if no
 * errors occured
 *
 * @note Shouldn't be too hard to do the multiple books extra credit using this
 * implementation
 */

/**
 * @brief Parses a line of numbers separated by a user-specified character
 * delimiter or a string error if parsing fails
 *
 * @param str The string to parse
 * @param delimiter The character delimiter: will attempt to parse numbers on
 * either side of the delimiter
 *
 * @return A Result object of either the vector of numbers or a string error if
 * there were parsing errors
 *
 * @note May get swapped out with a templated version if needed
 */
[[nodiscard]] Result<Vec<u64>> vector_from_chars(const String &str,
                                                 char delimiter);
} // namespace csv
