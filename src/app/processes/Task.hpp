#ifndef TASK_HPP
#define TASK_HPP

#include <string>
#include <iostream>
#include "../fileHandling/IO.hpp"
#include <sstream>


// Represents the type of operation to perform.
enum class Action {
    ENCRYPT,
    DECRYPT
};

// Represents a file processing task.
struct Task {

    std::string filePath;      // Stores the path of the file.
    std::fstream f_stream;     // Stores the opened file stream.
    Action action;             // Stores whether to encrypt or decrypt.

    // Initializes a Task by taking ownership of the file stream.
    Task(std::fstream &&stream, Action act, std::string filePath)
        : filePath(filePath), f_stream(std::move(stream)), action(act) {}

    // Converts the task into a string for storage or transmission.
    std::string toString() {

        std::ostringstream oss;      // Creates a string output stream.

        // Stores data in the format: filePath,ENCRYPT or filePath,DECRYPT
        oss << filePath << "," << (action == Action::ENCRYPT ? "ENCRYPT" : "DECRYPT");

        return oss.str();            // Returns the serialized task.
    }

    // Creates a Task object from its string representation.
    static Task fromString(const std::string& str) {

        std::istringstream iss(str);     // Creates an input stream from the string.

        std::string filePath;            // Stores the extracted file path.
        std::string actionStr;           // Stores the extracted action.

        // Splits the string using ',' as the delimiter.
        if (std::getline(iss, filePath, ',') &&
            std::getline(iss, actionStr)) {

            // Converts the action string into the corresponding enum.
            Action action = (actionStr == "ENCRYPT")
                                ? Action::ENCRYPT
                                : Action::DECRYPT;

            IO io(filePath);             // Opens the file using the IO class.

            std::fstream f_stream = std::move(io.getFileStream()); // Takes ownership of the file stream.

            // Returns a Task if the file opened successfully.
            if (f_stream.is_open()) {
                return Task(std::move(f_stream), action, filePath);
            }
            else {
                throw std::runtime_error("Failed to open file : " + filePath);
            }
        }
        else {
            throw std::runtime_error("Invalid task data format: " + str);
        }
    }
};

#endif