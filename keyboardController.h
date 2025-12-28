//
// Created by Valentin Correa on 28/12/25.
//
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include <GLFW/glfw3.h>
#include <string>
#include <Carbon/Carbon.h>
#define GLFW_EXPOSE_NATIVE_COCOA
#import <CoreServices/CoreServices.h>
#include "clipboardController.h"

#ifndef KEYBOARDCONTROLLER_H
#define KEYBOARDCONTROLLER_H

inline EventHotKeyRef gHotKeyRefs[8];

inline OSStatus hotKeyHandler(EventHandlerCallRef nextHandler, EventRef event, void* userData) {
    EventHotKeyID hkID;
    GetEventParameter(event, kEventParamDirectObject, typeEventHotKeyID, NULL, sizeof(hkID), NULL, &hkID);

    GLFWwindow* window = static_cast<GLFWwindow*>(userData);

    if(hkID.id == 10) {
        glfwShowWindow(window);
        glfwFocusWindow(window);
    } else {
        if (!history[hkID.id].empty()){
        setClipboard(history[hkID.id]);
        }
    }

    return noErr;
}

inline void initKeyboardShortcuts(GLFWwindow* window) {
    EventTypeSpec eventType;
    eventType.eventClass = kEventClassKeyboard;
    eventType.eventKind = kEventHotKeyPressed;
    InstallApplicationEventHandler(&hotKeyHandler, 1, &eventType, window, NULL);

    EventHotKeyID hotKeyID0 = {'htk1', 10};
    EventHotKeyID hotKeyID1 = {'htk1', 0};
    EventHotKeyID hotKeyID2 = {'htk1', 1};
    EventHotKeyID hotKeyID3 = {'htk1', 2};
    EventHotKeyID hotKeyID4 = {'htk1', 3};
    EventHotKeyID hotKeyID5 = {'htk1', 4};
    EventHotKeyID hotKeyID6 = {'htk1', 5};
    EventHotKeyID hotKeyID7 = {'htk1', 6};

    RegisterEventHotKey(9, optionKey | cmdKey, hotKeyID0, GetApplicationEventTarget(), 0, &gHotKeyRefs[0]);
    RegisterEventHotKey(kVK_ANSI_1, cmdKey | optionKey, hotKeyID1, GetApplicationEventTarget(), 0, &gHotKeyRefs[1]);
    RegisterEventHotKey(kVK_ANSI_2, cmdKey | optionKey, hotKeyID2, GetApplicationEventTarget(), 0, &gHotKeyRefs[2]);
    RegisterEventHotKey(kVK_ANSI_3, cmdKey | optionKey, hotKeyID3, GetApplicationEventTarget(), 0, &gHotKeyRefs[3]);
    RegisterEventHotKey(kVK_ANSI_4, cmdKey | optionKey, hotKeyID4, GetApplicationEventTarget(), 0, &gHotKeyRefs[4]);
    RegisterEventHotKey(kVK_ANSI_5, cmdKey | optionKey, hotKeyID5, GetApplicationEventTarget(), 0, &gHotKeyRefs[5]);
    RegisterEventHotKey(kVK_ANSI_6, cmdKey | optionKey, hotKeyID6, GetApplicationEventTarget(), 0, &gHotKeyRefs[6]);
    RegisterEventHotKey(kVK_ANSI_7, cmdKey | optionKey, hotKeyID7, GetApplicationEventTarget(), 0, &gHotKeyRefs[7]);
}

#endif //KEYBOARDCONTROLLER_H
