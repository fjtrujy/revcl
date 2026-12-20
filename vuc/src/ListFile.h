#ifndef VUC_LIST_FILE_H
#define VUC_LIST_FILE_H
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
#endif
