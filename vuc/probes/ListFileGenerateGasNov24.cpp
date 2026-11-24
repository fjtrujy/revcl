// Provisional ListFile::Generate at 0x0805a610: original EOF loop and return status.
#include <iostream>
#include <fstream>
#include <vector>
#include <string>

class ListFile {
public:
    bool Generate(const char *filename);
    int GetNumLines();
    bool PrintLine(int index, std::ofstream &file);
    bool Print(int start, int count, std::ofstream &file);
private:
    std::vector<std::string> lines_;
};

bool ListFile::Generate(const char *filename)
{
    std::ifstream input(filename);
    if (input.fail()) return false;
    while (!input.eof()) {
        char line[256] = "";
        input.getline(line, sizeof(line), '\n');
        std::string text(line);
        lines_.push_back(text);
    }
    return true;
}
