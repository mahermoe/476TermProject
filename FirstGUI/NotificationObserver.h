#pragma once
#include <string>

class NotificationObserver {
public:
	virtual void notify(const std::string& message) = 0;
};

// subject base

class PasswordSubject {
private:
	std::vector<NotificationObserver*> observers;
public:
	void attach(NotificationObserver* obs) {
		observers.push_back(obs);
	}

	void detach(NotificationObserver* obs) {
		observers.erase(std::remove(observers.begin(), observers.end(), obs),
			observers.end());
	}

protected:
	void notifyAll(const std::string& msg) {
		for (auto* obs : observers) obs->notify(msg);
	}
};