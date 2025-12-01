#pragma once
#include <string>
#include <random>

// Concrete Builder
class PasswordBuilder {
private:
    std::string password; // The Product

    static char randomChar(const std::string& charset) {
        static std::mt19937 rng(std::random_device{}());
        std::uniform_int_distribution<> dist(0, (int)charset.size() - 1);
        return charset[dist(rng)];
    }

public:
    PasswordBuilder& addUppercase(int count) {
        const std::string chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        for (int i = 0; i < count; i++) {
            password += randomChar(chars);
        }
        return *this;
    }
    PasswordBuilder& addLowercase(int count) {
        const std::string chars = "abcdefghijklmnopqrstuvwxyz";
        for (int i = 0; i < count; i++) {
            password += randomChar(chars);
        }
        return *this;
    }
    PasswordBuilder& addDigits(int count) {
        const std::string chars = "0123456789";
        for (int i = 0; i < count; i++) {
            password += randomChar(chars);
        }
        return *this;
    }
    PasswordBuilder& addSymbols(int count) {
        const std::string chars = "!@#$%^&*()-_=+[]{};:,.<>?";
        for (int i = 0; i < count; i++) {
            password += randomChar(chars);
        }
        return *this;
    }
    std::string build() { 
        static std::mt19937 rng(std::random_device{}());
        std::shuffle(password.begin(), password.end(), rng);
        return password;
    }
};

// Director
class PasswordDirector {
public:
    static std::string createStrongPassword(int length = 18) {
        PasswordBuilder builder;
        builder.addUppercase(4).addLowercase(8).addDigits(3).addSymbols(3);
        return builder.build();
    }
};
