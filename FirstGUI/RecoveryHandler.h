#pragma once
#include <string>

class RecoveryHandler {
protected:
    RecoveryHandler* successor;
public:
    RecoveryHandler() : successor(nullptr) {}
    void setSuccessor(RecoveryHandler* n) { successor = n; }

    virtual bool handle(const std::vector<std::string>& answers, int index) = 0;
};

class QuestionHandler : public RecoveryHandler {
private:
    std::string expectedAnswer;
public:
    QuestionHandler(const std::string& ans) : expectedAnswer(ans) {}

    bool handle(const std::vector<std::string>& answers, int index) override {

        if (index >= answers.size()) return false;

        if (answers[index] == expectedAnswer) {
            if (successor) {
                return successor->handle(answers, index + 1);
            }
            return true;
        }
        
        return false;
    }
};