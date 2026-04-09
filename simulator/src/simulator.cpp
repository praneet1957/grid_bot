#include "simulator.h"

std::shared_ptr<Simulator> Simulator::simulator_ = nullptr;

std::shared_ptr<Simulator> Simulator::get_instance(){
    if(simulator_ == nullptr){
        simulator_ = std::shared_ptr<Simulator>(new Simulator());
    }
    return simulator_;
}


Simulator::Simulator(){
    params_     =  Parameters::get_instance();
    grid_       = Grid(static_cast<int>(params_->grid_width()),static_cast<int>(params_->grid_height()), params_->walls_list());
    std::cout << "Initialized grid with width: " << params_->grid_width() << " and height: " << params_->grid_height() << std::endl;
    bot_pos_    = params_->start_pos();
    target_pos_ = params_->target_pos();
}

void Simulator::play(const Action& action,double& reward, bool& reached_goal){
    int x = bot_pos_.first;
    int y = bot_pos_.second;
    bool hit_wall = false;

    switch (action){
        case Action::UP:
            y=y+1;
            break;
        case Action::DOWN:
            y=y-1;
            break;
        case Action::LEFT:
            x=x-1;
            break;
        case Action::RIGHT:
            x=x+1;
            break;
        default:
            throw std::invalid_argument("Invalid action");
    }

    if(grid_.is_cell_wall(x,y)){
        hit_wall = true;
        // std::cout<<" Hit wall at position , x= "  <<x <<" y= "<< y << std::endl;
    } else {
        bot_pos_ = {x,y};
    }
    compute_reward(reward, hit_wall);
    reached_goal = (bot_pos_ == target_pos_);
    return;
}

void Simulator::compute_reward(double& reward, const bool hit_wall){
    if(bot_pos_ == target_pos_){
        reward = 100.0;
    } else if (hit_wall){
        reward = -5.0;
    } else {
        reward = 0.0;
    }
}

void Simulator::reset(){
    bot_pos_ = params_->start_pos();
    target_pos_ = params_->target_pos();
}


