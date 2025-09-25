#include <fstream>
#include <iostream>
#include <map>
#include <string>

namespace rd {

    class Reader {

        private:
            std::map<std::string, bool> map =
            {
                {"-h", false}, {"calc", false}

            };

        public:
            bool erro{false};                  
            bool verify(int argc, char* argv[]);
            bool isInteger(std::string s);

    };
};