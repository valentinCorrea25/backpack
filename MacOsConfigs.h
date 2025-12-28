#include "imgui.h"
#include <GLFW/glfw3.h>
#include <string>
#include <Carbon/Carbon.h>
#include <Cocoa/Cocoa.h>
#define GLFW_EXPOSE_NATIVE_COCOA
#include <GLFW/glfw3native.h>
#import <CoreServices/CoreServices.h>

//
// Created by Valentin Correa on 28/12/25.
//

#ifndef MACOSCONFIGS_H
#define MACOSCONFIGS_H

inline void SetupWindowBehavior(GLFWwindow* window) {
    NSWindow* nsWindow = glfwGetCocoaWindow(window);
    nsWindow.collectionBehavior = NSWindowCollectionBehaviorMoveToActiveSpace;
}

inline void WindowCloseCallback(GLFWwindow* window) {
    glfwSetWindowShouldClose(window, GLFW_FALSE);
    glfwHideWindow(window);
}

inline void SetupMenuBar(GLFWwindow* window) {
    NSStatusBar *statusBar = [NSStatusBar systemStatusBar];
    NSStatusItem *statusItem = [statusBar statusItemWithLength:NSSquareStatusItemLength];
    [statusItem retain];

    NSImage *icon = [NSImage imageNamed:@"statusicon"];
    statusItem.button.image = icon;

    NSMenu *menu = [[NSMenu alloc] init];
    NSMenuItem *showItem = [[NSMenuItem alloc] initWithTitle:@"Show Backpack"
                                                      action:@selector(unhide:)
                                               keyEquivalent:@""];
    [showItem setTarget:NSApp];
    [menu addItem:showItem];
    NSMenuItem *quitItem = [[NSMenuItem alloc] initWithTitle:@"Quit"
                                                  action:@selector(terminate:)
                                                keyEquivalent:@"q"];
    [quitItem setTarget:NSApp];
    [menu addItem:quitItem];

    statusItem.menu = menu;
}
#endif //MACOSCONFIGS_H
