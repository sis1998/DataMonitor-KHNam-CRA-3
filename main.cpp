#include <windows.h>
#include <conio.h>
#include <cstdio>
#include "DataStore.h"
#include "Renderer.h"
#include "InputHandler.h"

static constexpr int REFRESH_TICKS  = 200; // 200 × 50ms = 10초
static constexpr int TICK_MS        = 50;
static const char*  DATA_PATH       = "data.json";

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    DataStore    store;
    Renderer     renderer;
    InputHandler handler;
    std::string  statusMsg;

    if (!store.load(DATA_PATH)) {
        printf("오류: data.json 파싱에 실패했습니다. 파일을 확인하세요.\n");
        return 1;
    }

    bool running = true;
    while (running) {
        renderer.draw(store, statusMsg);
        statusMsg.clear();

        int  ticks      = 0;
        bool refreshNow = false;

        while (ticks < REFRESH_TICKS && !refreshNow) {
            Sleep(TICK_MS);
            ++ticks;

            if (!_kbhit()) continue;

            char key = static_cast<char>(_getch());
            char upper = static_cast<char>(toupper(static_cast<unsigned char>(key)));

            if (upper == 'Q') {
                running     = false;
                refreshNow  = true;
            } else if (upper == 'A' || upper == 'D' || upper == 'E') {
                handler.prompt(upper, store, statusMsg);
                refreshNow = true;
            }
        }

        if (!running) break;

        // 10초 경과 시 파일 재로드 (외부 변경 반영)
        if (!refreshNow) {
            store.load(DATA_PATH);
        }
    }

    return 0;
}
