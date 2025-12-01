#pragma once
#include <string>
#include <algorithm> 
#include <ctime>     
#include "UserData.h"
#include "UserStore.h"
#include "NotificationObserver.h"

class UserSession : public PasswordSubject
{
private:
	bool loggedIn;
	UserData* currentUser;
	std::string currentEmail;

	UserSession() : loggedIn(false), currentUser(nullptr) {}

	UserSession(const UserSession&) = delete;
	UserSession* operator=(const UserSession&) = delete;

public:
	static UserSession& Instance() {
		static UserSession instance;
		return instance;
	}

	bool StartSession(const std::string& email) {
		UserData* data = UserStore::Instance().GetUserData(email);

		if (data == nullptr) {
			return false; // Session cant start cause no data
		}

		loggedIn = true;
		currentEmail = email;
		currentUser = data;
		return true;
	}

	void EndSession() {
		loggedIn = false;
		currentEmail.clear();
		currentUser = nullptr;
	}

	void checkPasswordStrength() {
		if (!loggedIn) return;

		if (currentUser->getPassword().size() < 12) {
			notifyAll("Weak master password detected!");
		}
	}

	void checkItemPasswordStrength(std::string id) {
		if (!loggedIn) return;
		
		UserData* u = UserSession::Instance().GetUserData();
		LoginItem* existing = u->getLoginItemById(id);
		if (existing) {
			if (existing->getPassword().size() < 12) {
				notifyAll("Weak password for " + existing->getSiteName() + " detected!");
			}
		}
		else {
			wxMessageBox("Login Item Doesn't Exist?!", "Program Error");
		}
	}

	void checkCardExpiryDate(std::string cardId) {
		if (!loggedIn) return;

		CardItem* targetCard = currentUser->getCardItemById(cardId);
		
		if (!targetCard) {
			return;
		}

		std::string expiry = targetCard->getExpiry();

		// Length Check
		if (expiry.length() != 5 || expiry[2] != '/') {
			notifyAll("Expiry Date for card # " + targetCard->getNumber() + " not formatted strictly as MM/YY.");
			return;
		}

		std::string monthStr = expiry.substr(0, 2);
		std::string yearStr = expiry.substr(3, 2);

		// Character Check
		bool monthValid = std::all_of(monthStr.begin(), monthStr.end(), ::isdigit);
		bool yearValid = std::all_of(yearStr.begin(), yearStr.end(), ::isdigit);

		if (!monthValid || !yearValid) {
			notifyAll("Expiry Date for card # " + targetCard->getNumber() + " contains non-numeric characters in month or year.");
			return;
		}

		// Check Valid Month Range
		int expMonth = std::stoi(monthStr);
		int expYearTwoDigit = std::stoi(yearStr);

		if (expMonth < 1 || expMonth > 12) {
			notifyAll("Expiry Date for card # " + targetCard->getNumber() + " has an invalid month value (must be 01-12).");
			return;
		}

		// Get Date
		std::time_t now = std::time(0);
		std::tm current_tm = {};

		#ifdef _WIN32
		localtime_s(&current_tm, &now);
		#else
		localtime_r(&now, &current_tm);
		#endif

		// Years since 1900: to a 2-digit #
		int currentYearTwoDigit = (current_tm.tm_year + 1900) % 100;
		int currentMonth = current_tm.tm_mon + 1;

		// Actual Check
		if (expYearTwoDigit < currentYearTwoDigit) {
			notifyAll("Card # " + targetCard->getNumber() + " has already expired (Expired " + expiry + ").");
		}
		else if (expYearTwoDigit == currentYearTwoDigit) {
			if (expMonth < currentMonth) {
				notifyAll("Card # " + targetCard->getNumber() + " has already expired (Expired " + expiry + ").");
			}
		}

	}
	
	// Getters

	bool isLoggedIn() const { return loggedIn; }

	std::string GetEmail() const { return currentEmail; }

	UserData* GetUserData() const {
		return currentUser;
	}
};

