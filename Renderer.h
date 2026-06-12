#pragma once
#include "DataStore.h"
#include <string>

class Renderer {
public:
    void draw(const DataStore& store, const std::string& statusMsg = "");
};
