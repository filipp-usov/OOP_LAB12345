#pragma once
#include <string>
#include <fstream>
#include <iostream>
#include <sstream>

class FileValidator {
public:
    static unsigned int calculateChecksum(const std::string& data) {
        unsigned int checksum = 0;
        for (char c : data) checksum ^= (unsigned char)c;
        return checksum;
    }

    static bool validateSignature(std::istream& stream) {
        std::string sig;
        stream >> sig;
        return sig == "GAME_SAVE_V1";
    }

    static bool validateVersion(std::istream& stream) {
        std::string tag; int ver;
        stream >> tag >> ver;
        return (tag == "VERSION" && ver == 1);
    }

    static bool validate(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) return false;

        if (!validateSignature(file)) {
            std::cout << "[Validator] Invalid signature!\n";
            return false;
        }
        if (!validateVersion(file)) {
            std::cout << "[Validator] Invalid version!\n";
            return false;
        }
        return true;
    }
};