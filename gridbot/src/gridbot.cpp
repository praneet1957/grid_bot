#include "gridbot.h"

std::shared_ptr<GridBot> GridBot::gridbot_ = nullptr;

// In the get_instance() method
std::shared_ptr<GridBot> GridBot::get_instance() {
    if (gridbot_ == nullptr) {
        gridbot_ = std::shared_ptr<GridBot>(new GridBot());
    }
    return gridbot_;
}

GridBot::GridBot(){
    std::cout << "Initializing GridBot..." << std::endl;
    params_ = Parameters::get_instance();
        std::cout << "Initializing params_..." << std::endl;

    algorithm_ = std::make_shared<TDLambdaAgent>();
        std::cout << "Initializing algorithm_..." << std::endl;

    simulator_ = std::make_shared<Simulator>();
        std::cout << "Initializing simulator_..." << std::endl;

    visualiser_ = Visualiser::get_instance();
        std::cout << "Initializing visualiser_..." << std::endl;

    th_gridbot_ = std::thread(&GridBot::run, this);
        std::cout << "Initializing th_gridbot_..." << std::endl;

    flg_run_ = true;
}

void GridBot::run(){
    double reward = 0.0;
    Action action;
    bool reached_goal = false;

    try {
        while(flg_run_){
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            simulator_->get_bot_position(bot_pos_);
            algorithm_->run(reward, bot_pos_);
            algorithm_->get_action(action);
            simulator_->play(action, reward, reached_goal);
            if (epoch_ % params_->visualisation_interval() == 0 ){
                // visualiser_->render_frame(bot_pos_);
            }

            iteration_++;
            if(reached_goal){
                simulator_->get_bot_position(bot_pos_);
                algorithm_->run(reward, bot_pos_);
                std::cout << "Goal reached in " << iteration_ << " iterations!" << std::endl;
                reset();
            } 
        }
    } catch (const std::exception& e) {
        std::cerr << "Exception in GridBot run loop: " << e.what() << std::endl;
        flg_run_ = false;
    } catch (...) {
        std::cerr << "Unknown exception in GridBot run loop." << std::endl;
        flg_run_ = false;
    }
    algorithm_->save_q_table();
}

void GridBot::reset(){
    // change with random start position next time
    iteration_ = 0;
    epoch_++;
    std::cout << " epoch count  " << epoch_ << std::endl;
    bot_pos_ = params_->start_pos();
    simulator_->reset();
    algorithm_->reset();
}

void GridBot::stop(){
    flg_run_ = false;
    if(th_gridbot_.joinable()){
        th_gridbot_.join();
    }
}