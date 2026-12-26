#include "Book.hpp"
#include "Csv.hpp"
#include "Patron.hpp"
#include "Types.hpp"
#include <filesystem>
#include <iostream>

void output_error(const String &err) {
    std::cerr << "[ERROR] " << err << '\n';
}

int main(int argc, char *argv[]) {
    Path data = std::filesystem::current_path() / "data";
    Path lib_path = data / "library.csv";
    Path patron_path = data / "patrons.csv";

    try {
        auto lib = csv::load_books(lib_path);
        for (const Book &book : lib) {
            std::cout << book << '\n';
        }
    } catch (const csv::Errors &errors) {
        for (const String &err : errors) {
            std::cout << err << '\n';
        }
    }

    try {
        auto patrons = csv::load_patrons(patron_path);
        for (const Patron &patron : patrons) {
            std::cout << patron << '\n';
        }
    } catch (const csv::Errors &errors) {
        for (const String &err : errors) {
            std::cout << err << '\n';
        }
    }

    std::cout << '\n';
    return 0;
}
