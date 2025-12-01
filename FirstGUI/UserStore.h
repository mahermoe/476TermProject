#pragma once
#include <unordered_map>
#include <string>
#include "UserData.h"
#include <regex>
#include "sqlite/sqlite3.h"

class UserStore {

private:
	UserStore() = default;
	std::unordered_map<std::string, UserData*> users;

public:
	static UserStore& Instance() {
		static UserStore instance;
		return instance;
	}

	~UserStore() {
		for (auto const& pair : users) {
			delete pair.second;
		}
		users.clear();
	}

	bool RegisterUser(const std::string& email, const std::string& password,
		const std::string& a1, const std::string& a2, const std::string& a3) {
		//----//
		// Check if email already exists
		if (users.find(email) != users.end()) {
			return false;
		}

		// Create userdata
		UserData* data = new UserData(email, password, a1, a2, a3);
		// Store in the map
		users[email] = data;

		UserStore::Instance().SaveToDatabase("userdata.db");
		return true;
	}

	bool ValidateUser(const std::string& email, const std::string& password) {
		if (!(users.find(email) != users.end())) return false;
		return users[email]->getPassword() == password;
	}

	bool isValidEmail(const std::string& email) {
		const std::regex pattern(
			R"((^[A-Z0-9._%+-]+@[A-Z0-9.-]+\.[A-Z]{2,}$))",
			std::regex_constants::icase
		);

		return std::regex_match(email, pattern);
	}

	UserData* GetUserData(const std::string& email) {
		auto it = users.find(email);
		if (it == users.end()) {
			return nullptr; // user doesn't exist
		}
		return it->second;
	}

	//-----//----//----DB----\\----\\----\\

	void LoadFromDatabase(const std::string& filename) {
		sqlite3* db;
		if (sqlite3_open(filename.c_str(), &db) != SQLITE_OK)
			return;

		// Create table if missing (first time)
		const char* createSQL = R"(
			CREATE TABLE IF NOT EXISTS Users (
				email TEXT PRIMARY KEY,
				password TEXT,
				a1 TEXT, a2 TEXT, a3 TEXT
			);
			CREATE TABLE IF NOT EXISTS Logins (
				id TEXT PRIMARY KEY,
				email TEXT,
				siteName TEXT,
				username TEXT,
				password TEXT
			);
			CREATE TABLE IF NOT EXISTS Cards (
				id TEXT PRIMARY KEY,
				email TEXT,
				cardType TEXT,
				number TEXT,
				expiryDate TEXT,
				cvv TEXT
			);
		)";
		sqlite3_exec(db, createSQL, nullptr, nullptr, nullptr);

		// Load Users into vector
		const char* userSQL = "SELECT email, password, a1, a2, a3 FROM Users;";
		sqlite3_stmt* stmt;
		sqlite3_prepare_v2(db, userSQL, -1, &stmt, nullptr);

		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			std::string email = (const char*)sqlite3_column_text(stmt, 0);
			std::string password = (const char*)sqlite3_column_text(stmt, 1);
			std::string a1 = (const char*)sqlite3_column_text(stmt, 2);
			std::string a2 = (const char*)sqlite3_column_text(stmt, 3);
			std::string a3 = (const char*)sqlite3_column_text(stmt, 4);

			users[email] = new UserData(email, password, a1, a2, a3);
		}
		sqlite3_finalize(stmt);

		// Load Login Items to User (through email)
		const char* loginSQL = "SELECT id, email, siteName, username, password FROM Logins;";
		sqlite3_prepare_v2(db, loginSQL, -1, &stmt, nullptr);

		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			std::string id = (const char*)sqlite3_column_text(stmt, 0);
			std::string email = (const char*)sqlite3_column_text(stmt, 1);
			std::string site = (const char*)sqlite3_column_text(stmt, 2);
			std::string user = (const char*)sqlite3_column_text(stmt, 3);
			std::string pass = (const char*)sqlite3_column_text(stmt, 4);

			if (users.count(email)) // If email logged for item exists as user
			{
				LoginItem item(site, user, pass);
				users[email]->loginItems.push_back(item);
			}
		}
		sqlite3_finalize(stmt);

		// Load Card Items to User (through email)
		const char* cardSQL = "SELECT id, email, cardType, number, expiryDate, cvv FROM Cards;";
		sqlite3_prepare_v2(db, cardSQL, -1, &stmt, nullptr);

		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			std::string id = (const char*)sqlite3_column_text(stmt, 0);
			std::string email = (const char*)sqlite3_column_text(stmt, 1);
			std::string type = (const char*)sqlite3_column_text(stmt, 2);
			std::string number = (const char*)sqlite3_column_text(stmt, 3);
			std::string expiry = (const char*)sqlite3_column_text(stmt, 4);
			std::string cvv = (const char*)sqlite3_column_text(stmt, 5);

			if (users.count(email)) // If email logged for item exists as user
			{
				CardItem item(type, number, expiry, cvv);
				users[email]->cardItems.push_back(item);
			}
		}
		sqlite3_finalize(stmt);

		sqlite3_close(db);

	}

	void SaveToDatabase(const std::string& filename) {
		sqlite3* db;
		sqlite3_open(filename.c_str(), &db);

		// Delete old data
		sqlite3_exec(db, "DELETE FROM Users;", nullptr, nullptr, nullptr);
		sqlite3_exec(db, "DELETE FROM Logins;", nullptr, nullptr, nullptr);
		sqlite3_exec(db, "DELETE FROM Cards;", nullptr, nullptr, nullptr);

		// Reinsert Users from vector
		const char* userSQL = "INSERT INTO Users (email, password, a1, a2, a3) VALUES (?, ?, ?, ?, ?);";
		sqlite3_stmt* stmt;

		for (auto& pair : users) { // pair is Email to [userdata]
			UserData* u = pair.second; // first would be the key (email)

			sqlite3_prepare_v2(db, userSQL, -1, &stmt, nullptr);
			sqlite3_bind_text(stmt, 1, u->getEmail().c_str(), -1, SQLITE_TRANSIENT);
			sqlite3_bind_text(stmt, 2, u->getPassword().c_str(), -1, SQLITE_TRANSIENT);
			sqlite3_bind_text(stmt, 3, u->getA1().c_str(), -1, SQLITE_TRANSIENT);
			sqlite3_bind_text(stmt, 4, u->getA2().c_str(), -1, SQLITE_TRANSIENT);
			sqlite3_bind_text(stmt, 5, u->getA3().c_str(), -1, SQLITE_TRANSIENT);
			sqlite3_step(stmt);
			sqlite3_finalize(stmt);

			// Reinsert every login item to its respective user (email)
			const char* loginSQL = "INSERT INTO Logins (id, email, siteName, username, password) VALUES (?, ?, ?, ?, ?);";
			for (auto& login : u->loginItems)
			{
				sqlite3_prepare_v2(db, loginSQL, -1, &stmt, nullptr);
				sqlite3_bind_text(stmt, 1, login.getId().c_str(), -1, SQLITE_TRANSIENT);
				sqlite3_bind_text(stmt, 2, u->getEmail().c_str(), -1, SQLITE_TRANSIENT);
				sqlite3_bind_text(stmt, 3, login.getSiteName().c_str(), -1, SQLITE_TRANSIENT);
				sqlite3_bind_text(stmt, 4, login.getUsername().c_str(), -1, SQLITE_TRANSIENT);
				sqlite3_bind_text(stmt, 5, login.getPassword().c_str(), -1, SQLITE_TRANSIENT);
				sqlite3_step(stmt);
				sqlite3_finalize(stmt);
			}

			// Reinsert every card item to its respective user (email)
			const char* cardSQL = "INSERT INTO Cards (id, email, cardType, number, expiryDate, cvv) VALUES (?, ?, ?, ?, ?, ?);";
			for (auto& card : u->cardItems)
			{
				sqlite3_prepare_v2(db, cardSQL, -1, &stmt, nullptr);
				sqlite3_bind_text(stmt, 1, card.getId().c_str(), -1, SQLITE_TRANSIENT);
				sqlite3_bind_text(stmt, 2, u->getEmail().c_str(), -1, SQLITE_TRANSIENT);
				sqlite3_bind_text(stmt, 3, card.getCardType().c_str(), -1, SQLITE_TRANSIENT);
				sqlite3_bind_text(stmt, 4, card.getNumber().c_str(), -1, SQLITE_TRANSIENT);
				sqlite3_bind_text(stmt, 5, card.getExpiry().c_str(), -1, SQLITE_TRANSIENT);
				sqlite3_bind_text(stmt, 6, card.getCvv().c_str(), -1, SQLITE_TRANSIENT);
				sqlite3_step(stmt);
				sqlite3_finalize(stmt);
			}
		}

		sqlite3_close(db);
	}
};