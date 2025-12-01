#pragma once
#include <string>
#include <vector>
#include <random>

class LoginItem {
private:
	std::string id;
	std::string siteName;
	std::string username;
	std::string password;

public:
	LoginItem(std::string s, std::string u, std::string p) {
		this->siteName = s;
		this->username = u;
		this->password = p;
		this->id = generateId();
	}

	static std::string generateId() {
		static std::mt19937 rng(std::random_device{}());
		static std::uniform_int_distribution<int> dist(0, 15);

		std::string uid;
		for (int i = 0; i < 16; i++) {
			int v = dist(rng);
			uid += "0123456789ABCDEF"[v];
		}
		return uid;
	}

	std::string getId() const { return id; }
	std::string getSiteName() const { return siteName; }
	std::string getUsername() const { return username; }
	std::string getPassword() const { return password; }
	void setSiteName(std::string newSiteName) { siteName = newSiteName; }
	void setUsername(std::string newUsername) { username = newUsername; }
	void setPassword(std::string newPasswordName) { password = newPasswordName; }
};

class CardItem {
private:
	std::string id;
	std::string cardType;
	std::string number;
	std::string expiryDate;
	std::string cvv;

public:
	CardItem(std::string c, std::string n, std::string e, std::string cv) {
		this->cardType = c;
		this->number = n;
		this->expiryDate = e;
		this->cvv = cv;
		this->id = generateId();
	}

	static std::string generateId() {
		static std::mt19937 rng(std::random_device{}());
		static std::uniform_int_distribution<int> dist(0, 15);

		std::string uid;
		for (int i = 0; i < 16; i++) {
			int v = dist(rng);
			uid += "0123456789ABCDEF"[v];
		}
		return uid;
	}

	std::string getId() const { return id; }
	std::string getCardType() const { return cardType; }
	std::string getNumber() const { return number; }
	std::string getExpiry() const { return expiryDate; }
	std::string getCvv() const { return cvv; }
	void setCardType(std::string n) { cardType = n; }
	void setNumber(std::string n) { number = n; }
	void setExpiryDate(std::string n) { expiryDate = n; }
	void setCvv(std::string n) { cvv = n; }
};

class UserData {
private:
	std::string email;
	std::string masterPassword;
	std::string securityA1;
	std::string securityA2;
	std::string securityA3;
public:
	std::vector<LoginItem> loginItems;
	std::vector<CardItem> cardItems;

	UserData(std::string e, std::string ms, std::string a1, std::string a2, std::string a3) {
		this->email = e;
		this->masterPassword = ms;
		this->securityA1 = a1;
		this->securityA2 = a2;
		this->securityA3 = a3;
	}

	void pushLoginItem(LoginItem* loginItem) {
		if (loginItem != nullptr) {
			this->loginItems.push_back(*loginItem);
		}
	}

	void pushCardItem(CardItem* cardItem) {
		if (cardItem != nullptr) {
			this->cardItems.push_back(*cardItem);
		}
	}

	void removeCardItemById(const std::string& cardId) {
		for (auto i = cardItems.begin(); i != cardItems.end(); ++i) {
			if (i->getId() == cardId) {
				cardItems.erase(i);
				break;
			}
		}
	}

	void removeLoginItemById(const std::string& loginId) {
		for (auto i = loginItems.begin(); i != loginItems.end(); ++i) {
			if (i->getId() == loginId) {
				loginItems.erase(i);
				break;
			}
		}
	}

	CardItem* getCardItemById(const std::string& cardId) {
		for (auto i = cardItems.begin(); i != cardItems.end(); ++i) {
			if (i->getId() == cardId) {
				return &(*i);
			}
		}
		return nullptr;
	}

	LoginItem* getLoginItemById(const std::string& loginId) {
		for (auto i = loginItems.begin(); i != loginItems.end(); ++i) {
			if (i->getId() == loginId) {
				return &(*i);
			}
		}
		return nullptr;
	}

	void setPassword(std::string newPassWord) {
		this->masterPassword = newPassWord;
	}

	// GETTERS
	
	//std::vector<LoginItem> getLoginItems() const { return loginItems; }
	//std::vector<CardItem> getCardItems() const { return cardItems; }

	std::string getEmail() const { return email; }
	std::string getPassword() const { return masterPassword; }
	std::string getA1() const { return securityA1; }
	std::string getA2() const { return securityA2; }
	std::string getA3() const { return securityA3; }

	int getLoginCount() { return loginItems.size(); }
	int getCardCount() { return cardItems.size(); }
};