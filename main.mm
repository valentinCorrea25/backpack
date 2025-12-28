#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>
#include <string>
#include <thread>
#include <chrono>
#include <iostream>
#include <Carbon/Carbon.h>
#include <Cocoa/Cocoa.h>
#define GLFW_EXPOSE_NATIVE_COCOA
#include <GLFW/glfw3native.h>
#import <CoreServices/CoreServices.h>
#include "clipboardController.h"
#include "MacOsConfigs.h"
#include "keyboardController.h"
#include "WindowController.h"

@interface StatusBarDelegate : NSObject
- (void)menuDidClick:(id)sender;
@end

@implementation StatusBarDelegate
- (void)menuDidClick:(id)sender {
    NSLog(@"Menu item clicked");
}
@end

void EnableLaunchAtLogin(BOOL enable) {
    NSURL *appURL = [[NSBundle mainBundle] bundleURL];
    LSSharedFileListRef loginItems = LSSharedFileListCreate(NULL, kLSSharedFileListSessionLoginItems, NULL);

    if (loginItems) {
        if (enable) {
            LSSharedFileListItemRef item = LSSharedFileListInsertItemURL(
                loginItems,
                kLSSharedFileListItemLast,
                NULL,
                NULL,
                (__bridge CFURLRef)appURL,
                NULL,
                NULL
            );
            if (item) CFRelease(item);
        } else {
            UInt32 seed = 0;
            NSArray *currentItems = (__bridge NSArray *)LSSharedFileListCopySnapshot(loginItems, &seed);

            for (id item in currentItems) {
                LSSharedFileListItemRef itemRef = (__bridge LSSharedFileListItemRef)item;
                CFURLRef itemURL = NULL;

                if (LSSharedFileListItemResolve(itemRef, 0, &itemURL, NULL) == noErr) {
                    if (itemURL && CFEqual(itemURL, (__bridge CFURLRef)appURL)) {
                        LSSharedFileListItemRemove(loginItems, itemRef);
                    }
                    if (itemURL) CFRelease(itemURL);
                }
            }
        }
        CFRelease(loginItems);
    }
}

void closeProgram(){
    for(int i = 0; i < 4; i++) {
       UnregisterEventHotKey(gHotKeyRefs[i]);
    }
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwTerminate();
}


int main() {
    if (!glfwInit()) return -1;
    std::string lastContent = getClipboard();
    GLFWwindow* window = initWindow();

    SetupMenuBar(window);
    SetupWindowBehavior(window);
    initKeyboardShortcuts(window);
    EnableLaunchAtLogin(true);

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwHideWindow(window);
        }

        std::string currentContent = getClipboard();
        if (currentContent != lastContent){
            lastContent = currentContent;
            addToHistory(history, currentContent);
        }

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
        ImGui::Begin("Ventana", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);

        ImGui::Text("Current History");

        ImGui::Columns(3, nullptr, false);

        for (int i = 0; i < MAX_HISTORY_SLOTS-1; i++) {
            if (!history[i].empty()) {
                std::string label = std::to_string(i + 1) + ". " + history[i].substr(0, 1000);
                bool buttonPressed = ImGui::Button(label.c_str(), ImVec2(-1, 180));

                if (buttonPressed || (ImGui::IsItemFocused() && ImGui::IsKeyPressed(ImGuiKey_Enter))) {
                    onHistoryClick(history[i]);
                    glfwHideWindow(window);
                }
            }
            ImGui::NextColumn();
        }

        ImGui::Columns(1);

        ImGui::End();

        ImGui::Render();
        glClearColor(0.45f, 0.55f, 0.60f, 1.00f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }
    closeProgram();
    return 0;
}