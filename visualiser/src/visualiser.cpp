#include "visualiser.h"

std::shared_ptr<Visualiser> Visualiser::visualiser_ = nullptr;

std::shared_ptr<Visualiser> Visualiser::get_instance(){
    if(visualiser_ == nullptr){
        visualiser_ = std::shared_ptr<Visualiser>(new Visualiser());
    }
    return visualiser_;
}

Visualiser::Visualiser(){
    // Initialization code here
    params_ = Parameters::get_instance();

    // set grid
    init_window();
    std::cout << "Initializing grid..." << std::endl;
    rows_ = params_->grid_height();
    cols_ = params_->grid_width();
    grid_.resize(rows_, std::vector<Cell>(cols_, {0.0f, 0.0f, 0.0f}));
    std::cout << "Initializing grid size..." << std::endl;

    for(const auto& wall : params_->walls_list()){
        unsigned int x = static_cast<unsigned int>(wall.first);
        unsigned int y = static_cast<unsigned int>(wall.second);
        if(x>=0 && x<cols_ && y>=0 && y<rows_){
            grid_[static_cast<size_t>(y)][static_cast<size_t>(x)] = {1.0f, 1.0f, 1.0f}; // Wall cell
        }
    }

    for(size_t x=0; x<cols_; x++){
        grid_[0][x] = {1.0f, 1.0f, 1.0f}; // Top wall
        grid_[rows_-1][x] = {1.0f, 1.0f, 1.0f}; // Bottom wall
    }

    for(size_t y=0; y<rows_; y++){
        grid_[y][0] = {1.0f, 1.0f, 1.0f}; // Left wall
        grid_[y][cols_-1] = {1.0f, 1.0f, 1.0f}; // Right wall
    }
    
    std::cout << "Initializing walls..." << std::endl;


    std::pair<int,int> target = params_->target_pos();
    if( target.first>=0 && target.first< static_cast<int>(cols_) && target.second >=0 && target.second<static_cast<int>(rows_) ){
        grid_[static_cast<size_t>(target.second)][static_cast<size_t>(target.first)] = {0.0f, 1.0f, 0.0f}; // Target cell
    }
    std::cout << "Initializing target..." << std::endl;
    
    bot_pos_ = {0, 0};
    needs_render_ = false;
    flg_run_ = true;
    th_visualizer_ = std::thread(&Visualiser::run, this);
}

bool Visualiser::init_window() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return false;
    }

    window_ = glfwCreateWindow(800, 600, "OpenGL Window", nullptr, nullptr);
    if (!window_) {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return false;
    }

    // glfwMakeContextCurrent(window_);
    
    // // For <glad/glad.h>, pass the loader function
    // if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    //     std::cerr << "Failed to initialize GLAD\n";
    //     return false;
    // }

    std::cout << "OpenGL initialized successfully \n";
    return true;
}

void Visualiser::draw_cell(int row, int col, float r, float g, float b) {
    float cell_w = 2.0f / cols_;
    float cell_h = 2.0f / rows_;
    float x = -1.0f + col * cell_w;
    float y = -1.0f + row * cell_h;

    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + cell_w, y);
    glVertex2f(x + cell_w, y + cell_h);
    glVertex2f(x, y + cell_h);
    glEnd();
}

void Visualiser::draw_grid() {
    glColor3f(0.5f, 0.5f, 0.5f);
    glBegin(GL_LINES);
    for (int i = 0; i <= rows_; ++i) {
        float y = -1.0f + 2.0f * i / rows_;
        glVertex2f(-1.0f, y);
        glVertex2f(1.0f, y);
    } 
    for (int j = 0; j <= cols_; ++j) {
        float x = -1.0f + 2.0f * j / cols_;
        glVertex2f(x, -1.0f);
        glVertex2f(x, 1.0f);
    }
    glEnd();
}

void Visualiser::internal_render(){
    // Clear the screen
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw all cells
    for (int row = 0; row < rows_; ++row) {
        for (int col = 0; col < cols_; ++col) {
            const Cell& cell = grid_[row][col];
            draw_cell(row, col, cell.r, cell.g, cell.b);
        }
    }

    // TODO: Draw bot at bot_pos_ if needed
    if (bot_pos_.first >= 0 && bot_pos_.first < static_cast<int>(cols_) && 
        bot_pos_.second >= 0 && bot_pos_.second < static_cast<int>(rows_)) {
        // Draw bot as a blue cell (or any color you prefer)
        draw_cell(bot_pos_.second, bot_pos_.first, 0.0f, 0.0f, 1.0f); // Blue for bot
    }

    // Draw grid lines
    draw_grid();

    // Show the frame
    glfwSwapBuffers(window_);
    glfwPollEvents();
}

void Visualiser::render_frame(std::pair<int, int>& bot_pos) {
    std::lock_guard<std::mutex> lock(render_mutex_);
    bot_pos_ = bot_pos;
    needs_render_ = true;
}

void Visualiser::run(){
    try{
        // Make context current on THIS thread
        glfwMakeContextCurrent(window_);
        
        // Initialize GLAD on this thread
        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
            std::cerr << "Failed to initialize GLAD in render thread\n";
            return;
        }
        
        while (flg_run_ && !glfwWindowShouldClose(window_)) {
            if (needs_render_) {
                std::lock_guard<std::mutex> lock(render_mutex_);
                internal_render();
                needs_render_ = false;
            }
            
            glfwPollEvents(); // Keep window responsive
            std::this_thread::sleep_for(std::chrono::milliseconds(40)); // ~60 FPS
        }
    } catch (const std::exception& e){
        std::cerr << "Exception in Visualiser run loop: " << e.what() << std::endl;
    } catch (...) {
        std::cerr << "Unknown exception in Visualiser run loop." << std::endl;
    }
    stop();
}

void Visualiser::stop(){
    flg_run_ = false;

    // Cleanup when window closes
    glfwDestroyWindow(window_);
    glfwTerminate();

    // Join the visualization thread if it's still running
    if(th_visualizer_.joinable()){
        th_visualizer_.join();
    }
}
