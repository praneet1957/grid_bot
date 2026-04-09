#ifndef PARAMETERS_H
#define PARAMETERS_H
#include "utilities.h"
#include <iostream>
#include <fstream>
#include <string> 
#include <yaml-cpp/yaml.h>
#include <memory>

class Parameters{
    public:
        Parameters();
        ~Parameters()=default;

        unsigned int grid_width() const { return grid_width_; }
        unsigned int grid_height() const { return grid_height_; }   
        double learning_rate() const { return learning_rate_; }
        double discount_factor()  const { return discount_factor_; }
        double exploration_rate() const { return exploration_rate_; }
        double lambda_return() const { return lambda_return_; }
        unsigned int visualisation_interval() const { return visualisation_interval_;}
        const std::vector<std::pair<int,int>>& walls_list() const { return walls_; }
        const  std::pair<int,int>& target_pos() const { return target_pos_; }
        const std::pair<int,int>& start_pos() const { return start_pos_; } 

        static std::shared_ptr<Parameters> get_instance(); 

    private: 
        static std::shared_ptr<Parameters> params_ ;
        unsigned int grid_width_  = 10;
        unsigned int grid_height_ = 10;
        double learning_rate_     = 0.01;
        double discount_factor_   = 0.9;
        double exploration_rate_  = 0.1;
        double lambda_return_     = 0.8;
        unsigned int visualisation_interval_ = 10;
        std::pair<int,int> target_pos_ = {8,8};
        std::pair<int,int> start_pos_ = {1,1};
        std::vector<std::pair<int,int>> walls_;
        std::string parameters_file_ = "D:/Github/GridBot/build/config/gridbot.yaml";

        void read_parameters_from_file();
};

#endif