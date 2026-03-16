//
// Created by Azun on 15.03.2026.
//
#pragma once

#ifndef GRAPHICS_ENGINE_OPENGL_UIMODULE_H
#define GRAPHICS_ENGINE_OPENGL_UIMODULE_H


struct GLFWwindow;

namespace GraphicsEngine {
    class UIModule {
    public:
        static void on_window_created(GLFWwindow* window);
        static void on_window_close();
        static void on_ui_draw_begin();
        static void on_ui_draw_end();

        static void ShowExampleAppDockSpace(bool* p_open);
    };
}



#endif //GRAPHICS_ENGINE_OPENGL_UIMODULE_H