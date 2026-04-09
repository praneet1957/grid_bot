#include "parameters.h"

std::shared_ptr<Parameters> Parameters::params_ = nullptr;

std::shared_ptr<Parameters> Parameters::get_instance() {
    if (params_ == nullptr) {
        params_ = std::shared_ptr<Parameters>(new Parameters());
    }
    return params_;
}

Parameters::Parameters(){
    std::cout << "Reading parameters from file..." << std::endl;
    
    read_parameters_from_file();
    std::cout << "Read parameters from file..." << std::endl;

}

void Parameters::read_parameters_from_file(){

    std::ifstream fin(parameters_file_);
    if (!fin.is_open()) {
        std::cerr << "ERROR: Cannot open file: " << parameters_file_ << std::endl;
        return;
    }
    std::cout << "File opened successfully!" << std::endl;
    

    YAML::Node config;
    try {
        config = YAML::Load(fin);
        std::cout << "Config loaded. Top-level keys:" << std::endl;
        if (!config["LAMBDA_RETURN"]) {
            throw std::runtime_error("Missing parameter: LAMBDA_RETURN");
        }
        for (auto it : config) {
            std::cout << " - " << it.first.as<std::string>() << std::endl;
        }
    } catch (const std::exception& e) {
        std::cerr << "YAML parsing failed: " << e.what() << std::endl;
        return;  // Exit early on parse failure
    }
    
    fin.close();  // ← Close it AFTER loading (or let destructor handle it)

    try {
        grid_width_ = config["GRID_WIDTH"].as<unsigned int>();
        grid_height_ = config["GRID_HEIGHT"].as<unsigned int>();
        learning_rate_ = config["LEARNING_RATE"].as<double>();
        discount_factor_ = config["DISCOUNT_FACTOR"].as<double>();
        exploration_rate_ = config["EXPLORATION_RATE"].as<double>();
        visualisation_interval_ = config["VISUALISATION_INTERVAL"].as<unsigned int>();
        lambda_return_ = config["LAMBDA_RETURN"].as<double>();

        std::cout << "Reading parameters from file WALLS..." << std::endl;

        for (const auto &wall : config["WALLS"]){
            int x = wall[0].as<int>();
            int y = wall[1].as<int>();
            walls_.push_back({x, y});
        }

        target_pos_ = {config["TARGET_POS"][0].as<int>(), config["TARGET_POS"][1].as<int>()};
        start_pos_ = {config["START_POS"][0].as<int>(), config["START_POS"][1].as<int>()};
        
    } catch(const std::exception& e) {
        std::cout << "Error reading parameters from file: " << e.what() << std::endl;
        throw;
    } catch(...){
        std::cout << "Unknown error reading parameters from file." << std::endl;
        throw;
    }
}