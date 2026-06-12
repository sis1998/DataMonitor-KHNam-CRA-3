#include "DataStore.h"
#include "nlohmann/json.hpp"
#include <fstream>
#include <algorithm>

using json = nlohmann::json;

bool DataStore::load(const std::string& path) {
    path_ = path;
    std::ifstream file(path);
    if (!file.is_open()) {
        records_.clear();
        return true; // 파일 없으면 빈 상태로 시작
    }
    try {
        json j;
        file >> j;
        records_.clear();
        for (const auto& item : j) {
            Record r;
            r.id       = item.at("id").get<int>();
            r.name     = item.at("name").get<std::string>();
            r.birthday = item.at("birthday").get<std::string>();
            records_.push_back(r);
        }
        return true;
    } catch (...) {
        return false;
    }
}

bool DataStore::save() const {
    std::ofstream file(path_);
    if (!file.is_open()) return false;
    json j = json::array();
    for (const auto& r : records_) {
        j.push_back({ {"id", r.id}, {"name", r.name}, {"birthday", r.birthday} });
    }
    file << j.dump(2);
    return true;
}

const Record* DataStore::findById(int id) const {
    for (const auto& r : records_)
        if (r.id == id) return &r;
    return nullptr;
}

int DataStore::nextId() const {
    if (records_.empty()) return 1;
    return std::max_element(records_.begin(), records_.end(),
        [](const Record& a, const Record& b) { return a.id < b.id; })->id + 1;
}

void DataStore::add(const std::string& name, const std::string& birthday) {
    records_.push_back({ nextId(), name, birthday });
}

bool DataStore::remove(int id) {
    auto it = std::find_if(records_.begin(), records_.end(),
        [id](const Record& r) { return r.id == id; });
    if (it == records_.end()) return false;
    records_.erase(it);
    return true;
}

bool DataStore::update(int id, const std::string& name, const std::string& birthday) {
    for (auto& r : records_) {
        if (r.id != id) continue;
        if (!name.empty())     r.name     = name;
        if (!birthday.empty()) r.birthday = birthday;
        return true;
    }
    return false;
}
