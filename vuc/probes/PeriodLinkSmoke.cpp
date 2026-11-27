// Independent historical link fixture. No VUC function coverage credit.
#include <iostream>
#include <stdexcept>
int main(){try {throw std::runtime_error("historical link OK");} catch(const std::exception &e){std::cout << e.what() << std::endl;} return 0;}
