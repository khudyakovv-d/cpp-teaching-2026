#include "check.h"

#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

class Note {
public:
    explicit Note(std::string text) : text_(std::move(text)) {
        if (text_.empty() || text_.find_first_of("\r\n") != std::string::npos) {
            throw std::invalid_argument("note must be one non-empty line");
        }
    }
    const std::string& text() const { return text_; }

private:
    std::string text_;
};

void saveNote(std::ostream& output, const Note& note) {
    output << "note-v1\n" << note.text() << '\n';
    if (!output) {
        throw std::runtime_error("cannot save note");
    }
}

Note loadNote(std::istream& input) {
    std::string format;
    std::string text;
    if (!std::getline(input, format) || format != "note-v1" || !std::getline(input, text)) {
        throw std::runtime_error("invalid note format");
    }
    return Note{std::move(text)};
}

int main(int argc, char* argv[]) {
    try {
        if (argc == 1) {
            std::stringstream data;
            saveNote(data, Note{"Read chapter 2"});
            const Note restored = loadNote(data);
            check(restored.text() == "Read chapter 2", "note must survive a round trip");
            std::cout << "restored note: " << restored.text() << '\n';
        } else if (argc == 3 && std::string{argv[1]} == "save") {
            if (std::filesystem::exists(argv[2])) {
                throw std::runtime_error("note file already exists");
            }
            std::ofstream output{argv[2]};
            saveNote(output, Note{"Read chapter 2"});
            output.close();
            if (!output) {
                throw std::runtime_error("cannot close note file");
            }
            std::cout << "note saved\n";
        } else if (argc == 3 && std::string{argv[1]} == "load") {
            std::ifstream input{argv[2]};
            const Note restored = loadNote(input);
            std::cout << "loaded note: " << restored.text() << '\n';
        } else {
            throw std::invalid_argument("usage: persistence_demo [save|load FILE]");
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
