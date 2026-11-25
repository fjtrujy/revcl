// Experimental original ListFile generation with genuine stream writer predecessor.
// Provisional ListFile::Generate at 0x0805a610: original EOF loop and return status.
#include <iostream>
#include <fstream>
#include <vector>
#include <string>

class ListFile {
public:
    bool Generate(const char *filename);
    int GetNumLines();
    bool WriteToFile(const char *);
    bool PrintLine(int index, std::ofstream &file);
    bool Print(int start, int count, std::ofstream &file);
private:
    std::vector<std::string> lines_;
};

bool ListFile::WriteToFile(const char *path)
{
    std::ofstream output(path);
    if (!output) return false;
    int n=lines_.size();
    for (int i=0;i<n;++i) {
        output << i << ":\t" << lines_[i].c_str();
        output << std::endl;
    }
    return true;
}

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
