#ifndef VISUALISER_H
#define VISUALISER_H

#include <memory>
#include <iostream>
#include "utilities.h"
#include "parameters.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <chrono>
#include <thread>
#include <mutex>
#include <atomic>
#include <queue>

struct Cell {
    float r, g, b; // Color values (0.0 to 1.0)
};

class Visualiser{
    public:
        Visualiser();

        ~Visualiser()=default;

        static std::shared_ptr<Visualiser> get_instance();

        void run();

        void render_frame(std::pair<int, int>& bot_pos);

        void stop();

    private:
        static std::shared_ptr<Visualiser> visualiser_;
        std::shared_ptr<Parameters> params_;
        GLFWwindow* window_;
        unsigned int rows_;
        unsigned int cols_;
        std::vector<std::vector<Cell>> grid_;
        std::thread th_visualizer_;
        bool flg_run_ ;
        std::mutex render_mutex_;
        std::pair<int, int> bot_pos_;
        std::atomic<bool> needs_render_;

        bool init_window();

        void draw_cell(int row, int col, float r, float g, float b);

        void draw_grid();

        void internal_render();

};

#endif