#pragma once
#include "DataStore.h"
#include <string>

enum class Action { None, Quit };

class InputHandler {
public:
    Action prompt(char key, DataStore& store, std::string& statusMsg);

private:
    std::string readLine(const std::string& label, const std::string& current = "");
    bool        isValidDate(const std::string& s);
};
