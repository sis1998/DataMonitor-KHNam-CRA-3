#include "Renderer.h"
#include <cstdio>
#include <ctime>

static void cls() { system("cls"); }

static std::string currentTime() {
    std::time_t t = std::time(nullptr);
    struct tm tm_buf;
    localtime_s(&tm_buf, &t);
    char buf[32];
    std::strftime(buf, sizeof(buf), "%H:%M:%S", &tm_buf);
    return buf;
}

void Renderer::draw(const DataStore& store, const std::string& statusMsg) {
    cls();
    printf("========================================\n");
    printf("  DataMonitor v1.0  [10초마다 자동 갱신]\n");
    printf("  마지막 갱신: %s\n", currentTime().c_str());
    printf("========================================\n");
    printf(" %-4s  %-16s  %-12s\n", "ID", "이름", "생일");
    printf("----------------------------------------\n");

    const auto& records = store.getAll();
    for (const auto& r : records) {
        printf(" %-4d  %-16s  %-12s\n",
            r.id, r.name.c_str(), r.birthday.c_str());
    }

    printf("----------------------------------------\n");
    printf(" 총 %zu건\n\n", records.size());

    if (!statusMsg.empty()) {
        printf(" [%s]\n\n", statusMsg.c_str());
    }

    printf(" [A] 추가  [D] 삭제  [E] 수정  [Q] 종료\n");
    printf("========================================\n");
}
