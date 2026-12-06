#include "check.h"

#include <exception>
#include <iostream>
#include <string>
#include <utility>

class CatalogEntry {
public:
    CatalogEntry(std::string title, std::string author)
        : title_(std::move(title)), author_(std::move(author)) {}

    const std::string& title() const { return title_; }
    const std::string& author() const { return author_; }

    bool matches(const std::string& query) const {
        return title_.find(query) != std::string::npos
            || author_.find(query) != std::string::npos;
    }

private:
    std::string title_;
    std::string author_;
};

int main() {
    try {
        CatalogEntry entry{"The Hobbit", "J. R. R. Tolkien"};
        check(entry.matches("Hobbit"), "title must participate in search");
        check(entry.matches("Tolkien"), "author must participate in search");
        check(!entry.matches("Dune"), "unrelated query must not match");
        check(entry.matches(""), "empty query must match every entry");
        std::cout << "title: " << entry.title() << '\n';
        std::cout << std::boolalpha << "by Tolkien: " << entry.matches("Tolkien") << '\n';
        std::cout << "contains Dune: " << entry.matches("Dune") << '\n';
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
