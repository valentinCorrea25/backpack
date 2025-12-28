#ifndef CLIPBOARDCONTROLLER_H
#define CLIPBOARDCONTROLLER_H

#include <string>
#include <cstdio>
#include <string_view>

constexpr int MAX_HISTORY_SLOTS = 30 + 1;
inline std::string history[MAX_HISTORY_SLOTS] = {};


inline std::string getClipboard() {
    FILE* pipe = popen("pbpaste", "r");
    if (!pipe) return "";
    char buffer[128];
    std::string result;
    while (fgets(buffer, sizeof(buffer), pipe)){
        result += buffer;
    }
    pclose(pipe);
    return result;
}

inline void setClipboard(std::string_view text) {
    FILE* pipe = popen("pbcopy", "w");
    if (!pipe) return;
    fwrite(text.data(), 1, text.size(), pipe);
    pclose(pipe);
}

inline void addToHistory(std::string (&history)[MAX_HISTORY_SLOTS], std::string_view newText) {
    int startIndex = MAX_HISTORY_SLOTS-2;
    for (int i = startIndex; i >= 0; i--){
        if (history[i] == newText && i > 0){
            startIndex = i-1;
            break;
        }
    }
    for (int i = startIndex; i >= 0; i--){
        history[i + 1] = history[i];
    }
    history[0] = newText;
}

inline void onHistoryClick(const std::string_view content) {
    setClipboard(content);
}

#endif