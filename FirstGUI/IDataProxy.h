#pragma once
#include <string>
#include "UserData.h"

class IData {
public:
    virtual std::string getId() const = 0;
};

class CardItemProxy : public IData {
private:
    const CardItem& card;
    bool hidden;
public:
    CardItemProxy(const CardItem& c) : card(c), hidden(true) {}
    void toggle() { hidden = !hidden; }
    std::string getId() const override {
        return card.getId();
    }
    std::string getNumber() {
        return hidden ? "**** **** **** ****" : card.getNumber();
    }
    std::string getExpiry() {
        return hidden ? "**/**" : card.getExpiry();
    }
    std::string getCvv() {
        return hidden ? "***" : card.getCvv();
    }
    bool checkHidden() const { return hidden; }
};

class LoginItemProxy : public IData {
private:
    const LoginItem& login;
    bool hidden;
public:
    LoginItemProxy(const LoginItem& l) : login(l), hidden(true) {}
    void toggle() { hidden = !hidden; }
    std::string getId() const override {
        return login.getId();
    }
    std::string getUsername() {
        return hidden ? "****" : login.getUsername();
    }
    std::string getPassword() {
        return hidden ? "****" : login.getPassword();
    }
    bool checkHidden() const { return hidden; }
};