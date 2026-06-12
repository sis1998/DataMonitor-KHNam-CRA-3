#pragma once
#include "Record.h"
#include <vector>
#include <string>

class DataStore {
public:
    // true = 성공, false = 파싱 오류 (파일 없으면 빈 상태로 true 반환)
    bool load(const std::string& path);
    bool save() const;

    const std::vector<Record>& getAll() const { return records_; }
    const Record* findById(int id) const;

    void        add(const std::string& name, const std::string& birthday);
    bool        remove(int id);
    bool        update(int id, const std::string& name, const std::string& birthday);

private:
    std::vector<Record> records_;
    std::string         path_;
    int                 nextId() const;
};
