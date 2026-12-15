// Command-line argument parsing (original function at 0x0805b3e0).
#include <iostream>
#include <cstring>
char inputFileName[256] __attribute__((aligned(32))) = {};
char outputFileName[256] __attribute__((aligned(32))) = {};
char inputPath[256] __attribute__((aligned(32))) = {};
bool addSourceComments;
bool reduceConstantExpressions;
bool noWarnings;
extern bool error;

int ParseArguments(int argc, char **argv)
{
    if (argc <= 1) {
        std::cout << "VUC 2004.1 - VU compiler that generates a VCL file from a C like syntax.\n"
                     "(c)2004 Ola Olsson, Peter Pettersson\n"
                     "http://www.playstation2-linux.com/projects/vuc" << std::endl;
        return 0;
    }
    int i = 1;
    int options = 0;
    for (; i < argc; ++i) {
        char *argument = argv[i];
        if (argument[0] != '-' && argument[0] != '/') break;
        if (__builtin_strcmp(argument + 1, "comments") == 0 || __builtin_strcmp(argument + 1, "c") == 0)
            addSourceComments = true;
        else if (__builtin_strcmp(argument + 1, "reduce") == 0)
            reduceConstantExpressions = true;
        else if (__builtin_strcmp(argument + 1, "nowarnings") == 0 || __builtin_strcmp(argument + 1, "nw") == 0)
            noWarnings = true;
        else {
            error = true;
            std::cout << "Error: Invalid input argument.\n";
        }
        ++options;
    }
    if (options + 1 >= argc) {
        error = true;
        std::cout << "Error: Input file name missing.\n";
        return 0;
    }
    char *source = argv[options + 1];
    if (std::strlen(source) > 255) {
        error = true;
        std::cout << "Error: Output file name too long.\n";
        return 0;
    }
    std::strcpy(inputFileName, source);
    if (argc > options + 3) {
        char *destination = argv[options + 2];
        if (std::strlen(destination) > 255) {
            error = true;
            std::cout << "Error: Output file name too long.\n";
            return 0;
        }
        std::strcpy(outputFileName, destination);
#ifdef REVCL_VUC_NATIVE_ABI
        if (std::strcmp(inputFileName, outputFileName) == 0) {
            error = true;
            std::cout << "Error: Input and output file the same.\n";
            return 0;
        }
#endif
    } else {
        std::strcpy(outputFileName, argv[options + 1]);
        char *ext = std::strrchr(outputFileName, '.');
#ifdef REVCL_VUC_NATIVE_ABI
        // A dot in a directory name is not the source file extension.
        const char *separator = std::strrchr(outputFileName, '/');
        const char *backslash = std::strrchr(outputFileName, '\\');
        if (backslash && (!separator || backslash > separator)) separator=backslash;
        if (ext && separator && ext < separator) ext=0;
        const std::size_t stemLength = ext ? ext - outputFileName : std::strlen(outputFileName);
        if (stemLength + sizeof(".vcl") > sizeof(outputFileName)) {
            error = true;
            std::cout << "Error: Output file name too long.\n";
            return 0;
        }
#endif
        if (ext) __builtin_strcpy(ext, ".vcl");
        else __builtin_strcpy(outputFileName + __builtin_strlen(outputFileName), ".vcl");
        if (std::strcmp(inputFileName, outputFileName) == 0) {
            error = true;
            std::cout << "Error: Input and output file the same.\n";
            return 0;
        }
    }
    char *slash = std::strrchr(inputFileName, '/');
        if (!slash) slash = std::strrchr(inputFileName, '\\');
        if (slash) {
            unsigned size = (unsigned)(slash - inputFileName + 1);
            __builtin_memcpy(inputPath, inputFileName, size);
            inputPath[size] = 0;
        }
    return 1;
}
