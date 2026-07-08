#include <iostream>
#include <string>
#include <fstream>
#include "IO.hpp"
#include <string>
#include <sstream>



class ReadEnv {
    public:
        std::string getenv() {
        std::string env_path = ".env";
        
        
        IO io(env_path);   // Creates an IO object for the .env file.
        std::fstream f_stream = io.getFileStream(); // Gets the file stream from the IO object.
        std::stringstream buffer;          // Creates a buffer to hold the file contents.
        buffer << f_stream.rdbuf();        // Copies the entire file into the stringstream.
        std::string content = buffer.str(); // Converts the buffer into a std::string.

        return content;                    // Returns the complete file content.
        }
};