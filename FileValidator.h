#pragma once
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

    static bool validate(const std::string& filename, std::string& outJson) {
        std::ifstream file(filename); 
        if (!file.is_open()) return false;

        std::string sig, verTag, chkTag;
        int ver;
        unsigned int savedChecksum;
        file >> sig >> verTag >> ver >> chkTag >> savedChecksum;
        file.ignore(); 

        if (sig != "GAME_SAVE_V1" || ver != 1) {
            std::cout << "[Validator] Invalid signature or version!\n";
            return false;
        }

        std::stringstream buffer;
        buffer << file.rdbuf();
        outJson = buffer.str();

        if (calculateChecksum(outJson) != savedChecksum) {
            std::cout << "[Validator] Checksum mismatch!\n";
            return false;
        }
        return true;
    }
};