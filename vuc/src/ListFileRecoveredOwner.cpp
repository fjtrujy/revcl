// Historical match-only ListFile source unit with recovered method order.
// WriteToFile is exact; neighboring methods retain independent acceptance.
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

bool ListFile::PrintLine(int line, std::ofstream &output)
{
    if (line <= 0 || line >= GetNumLines()) return false;
    output << "; " << lines_[line - 1].c_str() << std::endl;
    return true;
}

bool ListFile::Print(int start, int count, std::ofstream &file)
{
    int number = GetNumLines();
    if (start < 0) { count -= start; start = 0; }
    int end = start + count;
    if (end > number) end = number;
    for (int i = start; i < end; ++i) PrintLine(i, file);
    return true;
}


bool ListFile::WriteToFile(const char *path)
{
    std::ofstream output(path);
    if (!output) return false;
    int n=lines_.size();
    for (int i=0;i<n;++i) {
        output << i << ":\t" << lines_[i].c_str() << std::endl;
    }
    return true;
}

int ListFile::GetNumLines() { return lines_.size(); }
