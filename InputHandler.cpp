#include "InputHandler.h"
#include <iostream>
#include <regex>
#include <cstdio>

static const std::regex DATE_PATTERN(R"(\d{4}-\d{2}-\d{2})");

bool InputHandler::isValidDate(const std::string& s) {
    return std::regex_match(s, DATE_PATTERN);
}

std::string InputHandler::readLine(const std::string& label, const std::string& current) {
    if (current.empty()) {
        printf("%s: ", label.c_str());
    } else {
        printf("%s (현재: %s, 엔터 시 유지): ", label.c_str(), current.c_str());
    }
    std::string line;
    std::getline(std::cin, line);
    return line;
}

Action InputHandler::prompt(char key, DataStore& store, std::string& statusMsg) {
    printf("\n");

    if (key == 'A') {
        std::string name, birthday;

        while (true) {
            name = readLine("이름 입력");
            if (!name.empty()) break;
            printf(" 이름은 빈 값에 둘 수 없습니다.\n");
        }
        while (true) {
            birthday = readLine("생일 입력 (YYYY-MM-DD)");
            if (isValidDate(birthday)) break;
            printf(" 올바르지 않은 날짜 형식입니다. (YYYY-MM-DD)\n");
        }

        store.add(name, birthday);
        statusMsg = store.save() ? "추가 완료" : "저장 실패";

    } else if (key == 'D') {
        int id = 0;
        while (true) {
            std::string raw = readLine("삭제할 ID 입력");
            try { id = std::stoi(raw); } catch (...) { id = 0; }
            if (store.findById(id)) break;
            printf(" 존재하지 않는 ID입니다.\n");
        }

        const Record* r = store.findById(id);
        printf(" '%s'을(를) 삭제하시겠습니까? (Y/N): ", r->name.c_str());
        std::string confirm;
        std::getline(std::cin, confirm);

        if (!confirm.empty() && (confirm[0] == 'Y' || confirm[0] == 'y')) {
            store.remove(id);
            statusMsg = store.save() ? "삭제 완료" : "저장 실패";
        } else {
            statusMsg = "취소되었습니다";
        }

    } else if (key == 'E') {
        int id = 0;
        while (true) {
            std::string raw = readLine("수정할 ID 입력");
            try { id = std::stoi(raw); } catch (...) { id = 0; }
            if (store.findById(id)) break;
            printf(" 존재하지 않는 ID입니다.\n");
        }

        const Record* r = store.findById(id);
        std::string name     = readLine("이름 입력", r->name);
        std::string birthday;
        while (true) {
            birthday = readLine("생일 입력 (YYYY-MM-DD)", r->birthday);
            if (birthday.empty() || isValidDate(birthday)) break;
            printf(" 올바르지 않은 날짜 형식입니다. (YYYY-MM-DD)\n");
        }

        store.update(id, name, birthday);
        statusMsg = store.save() ? "수정 완료" : "저장 실패";
    }

    return Action::None;
}
