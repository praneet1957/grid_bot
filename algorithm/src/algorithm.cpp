#include "algorithm.h"

//---------------------------QLearningAgent Implementation---------------------------
std::shared_ptr<QLearningAgent> QLearningAgent::q_learning_agent_ =nullptr;

std::shared_ptr<QLearningAgent> QLearningAgent::get_instance(){
    if(q_learning_agent_ == nullptr){
        q_learning_agent_ = std::shared_ptr<QLearningAgent>(new QLearningAgent());
    }
    return q_learning_agent_;
}

QLearningAgent::QLearningAgent(){
    params_           = Parameters::get_instance();
    learning_rate_    = params_->learning_rate();
    discount_factor_  = params_->discount_factor();
    exploration_rate_ = params_->exploration_rate();
    load_q_table();
}

void QLearningAgent::run(double& reward, const std::pair<int,int>& current_pos){
    // get start position
    encode_state(current_pos, current_state_);
    if(previous_state_ != -1){
        update_q_value(previous_state_, previous_action_,reward);   
    }
    select_action(current_state_);
    // std::cout<<" Selected action: " << static_cast<int>(action_) << std::endl;
    previous_state_ = current_state_;
    previous_action_ = action_;
}

void QLearningAgent::initialize_q_table(){
    // Initialize Q-table
    size_t state_size = static_cast<size_t>(params_->grid_width() * params_->grid_height());
    size_t action_size = 4;
    q_table_.resize(state_size, std::vector<double>(action_size, 0.0));
}

void QLearningAgent::encode_state(const std::pair<int,int>& state, int& encoded_state){
    // Encode the 2D state into a 1D representation
    encoded_state = state.second * static_cast<int>(params_->grid_width())+ state.first; 
}

void QLearningAgent::select_action(int state){
    // Q-Learning action selection with epsilon-greedy policy
    double rand_value = static_cast<double>(rand()) / RAND_MAX;
    if (rand_value < exploration_rate_) {
        action_ = static_cast<Action>(rand() % 4);
    } else {
        auto& q_values = q_table_[static_cast<unsigned int>(state)];
        auto best_action_index = std::distance(q_values.begin(), std::max_element(q_values.begin(), q_values.end()));
        action_ = static_cast<Action>(best_action_index);   
    }
}

void QLearningAgent::update_q_value(int prev_state, Action& prev_action, double& reward){
    auto& q_value = q_table_[static_cast<unsigned int>(prev_state)][static_cast<unsigned int>(prev_action)];
    auto& next_q_values = q_table_[static_cast<unsigned int>(current_state_)];
    double max_next_q = *std::max_element(next_q_values.begin(), next_q_values.end());
    q_value = q_value + learning_rate_ * (reward + discount_factor_ * max_next_q - q_value);
}

void QLearningAgent::reset(){
    previous_state_  = -1;
    current_state_   = -1;
    previous_action_ = Action::UP;
    action_          = Action::UP;
}


void QLearningAgent::save_q_table() {
    std::string filename = q_table_file_;
    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file for saving Q-table: " << filename << std::endl;
        return;
    }

    size_t rows = q_table_.size();
    size_t cols = q_table_.empty() ? 0 : q_table_[0].size();

    // Write dimensions (optional header line)
    file << rows << " " << cols << "\n";

    // Write Q-values row by row
    for (const auto& row : q_table_) {
        for (size_t j = 0; j < cols; ++j) {
            file << row[j];
            if (j + 1 < cols)
                file << " "; // space between values
        }
        file << "\n"; // new line for each state
    }

    file.close();
    std::cout << "Q-table saved to text file: " << filename << std::endl;
}

void QLearningAgent::load_q_table() {
    std::string filename = q_table_file_;
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "No existing Q-table found (" << filename << "), starting fresh." << std::endl;
        initialize_q_table();
        return;
    }

    size_t rows, cols;
    file >> rows >> cols;

    if (!file.good() || rows == 0 || cols == 0) {
        std::cerr << "Invalid Q-table format in file: " << filename << std::endl;
        initialize_q_table();
        return;
    }

    q_table_.assign(rows, std::vector<double>(cols, 0.0));

    // Read Q-values line by line
    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            if (!(file >> q_table_[i][j])) {
                std::cerr << "Error reading Q-table at row " << i << ", col " << j << std::endl;
                initialize_q_table();
                file.close();
                return;
            }
        }
    }

    file.close();
    std::cout << "Q-table loaded from text file: " << filename << std::endl;
}



// ---------------------------SARSA Agent Implementation---------------------------

std::shared_ptr<SARSAAgent> SARSAAgent::sarsa_agent_ = nullptr;

SARSAAgent::SARSAAgent() : QLearningAgent() {
    // SARSA-specific initialization if needed

}

std::shared_ptr<SARSAAgent> SARSAAgent::get_instance() {
    if (sarsa_agent_ == nullptr) {
        sarsa_agent_ = std::make_shared<SARSAAgent>();
    }
    return sarsa_agent_;
}

void SARSAAgent::run(double& reward, const std::pair<int,int>& current_pos){
    // get start position
    encode_state(current_pos, current_state_);
    if(previous_state_ != -1){
        select_action(current_state_);
        update_q_value(previous_state_, previous_action_,reward);   
    }
    select_action(current_state_);
    previous_state_ = current_state_;
    previous_action_ = action_;
}

void SARSAAgent::update_q_value(int prev_state, Action& prev_action, double& reward) {
    auto& q_value = q_table_[static_cast<unsigned int>(prev_state)][static_cast<unsigned int>(prev_action)];
    auto& next_q_value = q_table_[static_cast<unsigned int>(current_state_)][static_cast<unsigned int>(action_)];
    q_value = q_value + learning_rate_ * (reward + discount_factor_ * next_q_value - q_value);
}


//------------------ TD-lambda learning ----------------------------

std::shared_ptr<TDLambdaAgent> TDLambdaAgent::value_iteration_agent_ = nullptr;

std::shared_ptr<TDLambdaAgent> TDLambdaAgent::get_instance(){
    if(value_iteration_agent_ == nullptr){
        value_iteration_agent_ = std::make_shared<TDLambdaAgent>();
    }
    return value_iteration_agent_;
}

TDLambdaAgent::TDLambdaAgent(){
    params_           = Parameters::get_instance();
    learning_rate_    = params_->learning_rate();
    discount_factor_  = params_->discount_factor();
    exploration_rate_ = params_->exploration_rate();
    lambda_return_    = params_->lambda_return();
    load_v_table();
}

void TDLambdaAgent::reset(){
    previous_state_  = -1;
    current_state_   = -1;
    previous_action_ = Action::UP;
    action_          = Action::UP;

    train_on_history();
    history_.clear();
}


void TDLambdaAgent::train_on_history() {
    size_t state_size =
        static_cast<size_t>(params_->grid_width() * params_->grid_height());
    std::vector<unsigned int> visited_states;
    visited_states.resize(state_size, 0);

    for (int i= static_cast<int>(history_.size()) - 1; i>=0; i--) {
        // if(visited_states[history_[i].first])
        // continue;
        update_v_value(static_cast<int>(history_[i].first), history_[i].second, i);
        visited_states[history_[i].first] = 1;
        // std::cout << "Updated V-value for state x:=" << history_[i].first % static_cast<int>(params_->grid_width()) << " and y:=" << history_[i].first / static_cast<int>(params_->grid_width()) << " to " << v_table_[history_[i].first] << std::endl;
    }
}

void TDLambdaAgent::initialize_v_table() {
    size_t state_size =
        static_cast<size_t>(params_->grid_width() * params_->grid_height());
    v_table_.resize(state_size, 0.0); 
}

void TDLambdaAgent::encode_state(const std::pair<int,int>& state, int& encoded_state){
    // Encode the 2D state into a 1D representation
    encoded_state = state.second * static_cast<int>(params_->grid_width())+ state.first; 
}

void TDLambdaAgent::select_action(const std::pair<int,int>& state){
    // Value Iteration action selection with epsilon-greedy policy
    double rand_value = static_cast<double>(rand()) / RAND_MAX;
    if (rand_value < exploration_rate_) {
        action_ = static_cast<Action>(rand() % 4);
    } else {
        // For Value Iteration, we assume a simple greedy policy based on V-values
        // Here we just select a random action as a placeholder
        double best_value = -1e9;
        Action best_action = Action::UP;
        std::pair<int,int> next_state;
        next_state.first = state.first;
        next_state.second = state.second + 1;
        int encoded_next_state;
        encode_state(next_state, encoded_next_state);
        double v_value = v_table_[static_cast<unsigned int>(encoded_next_state)];
        if (v_value > best_value) {
            best_value = v_value;
            best_action = Action::UP;
        }

        next_state.first = state.first;
        next_state.second = state.second - 1;
        encode_state(next_state, encoded_next_state);
        v_value = v_table_[static_cast<unsigned int>(encoded_next_state)];
        if (v_value > best_value) {
            best_value = v_value;
            best_action = Action::DOWN;
        }

        next_state.first = state.first - 1;
        next_state.second = state.second;
        encode_state(next_state, encoded_next_state);
        v_value = v_table_[static_cast<unsigned int>(encoded_next_state)];
        if (v_value > best_value) {
            best_value = v_value;
            best_action = Action::LEFT;
        }

        next_state.first = state.first + 1;
        next_state.second = state.second;
        encode_state(next_state, encoded_next_state);
        v_value = v_table_[static_cast<unsigned int>(encoded_next_state)];
        if (v_value > best_value) {
            best_value = v_value;
            best_action = Action::RIGHT;
        }
        action_ = best_action;
    }
}

void TDLambdaAgent::update_v_value(unsigned int state, double reward, int index) {
    // Iterate through history and update V-values using lambda returns
    auto& v_value = v_table_[state];
    double lambda_return = 0.0;
    compute_lambda_returns(index, lambda_return);
    v_value = v_value + learning_rate_ * (lambda_return - v_value);
    v_table_[state] = v_value;
    // std::cout << "Reward for state x:=" << history_[i].first % static_cast<int>(params_->grid_width()) << " and y:=" << history_[i].first / static_cast<int>(params_->grid_width()) << " is " << history_[i].second << std::endl;
    // std::cout << "Updated V-value for state x:=" << history_[i].first % static_cast<int>(params_->grid_width()) << " and y:=" << history_[i].first / static_cast<int>(params_->grid_width()) << " to " << v_value << std::endl;
}

void TDLambdaAgent::compute_lambda_returns(int curr_idx, double& lambda_return){
    // Implement lambda return computation if needed
    int max_size = static_cast<int>(history_.size());
    lambda_return = 0.0;

    double g_n_1_return = 0.0;

    for(int n = 1 ; n <= max_size - curr_idx; n++){
        double g_n_return = 0.0;
        compute_n_returns(curr_idx, n, g_n_return, g_n_1_return);
        double lambda_weight = pow(0.9, n-1) * (1 - 0.9);
        lambda_return += lambda_weight * g_n_return;
        g_n_1_return = g_n_return;
    }

}

void TDLambdaAgent::compute_n_returns(int curr_idx, int n_steps, double& g_n_return, double& g_n_1_return){
    // Implement n-step return computation if needed
    int max_size = static_cast<int>(history_.size());
    g_n_return = 0.0;

    if(curr_idx + n_steps< max_size) {
        // std::cout << "History return from index out of " <<  max_size << "is" <<  curr_idx + n_steps -1 << std::endl;
        g_n_return += g_n_1_return + history_[curr_idx + n_steps-1].second * pow(discount_factor_, n_steps-1) - (1 - discount_factor_) * pow(discount_factor_, n_steps-1) * v_table_[history_[curr_idx + n_steps-1].first];
        g_n_return += (1 - discount_factor_) * pow(discount_factor_, n_steps) * v_table_[history_[curr_idx + n_steps].first];

    } else if (curr_idx + n_steps == max_size) {
        // std::cout << "History return from index outt of " <<  max_size << "is" <<  curr_idx + n_steps -1 << std::endl;
        // std::cout<<"history"<<history_[curr_idx + n_steps-1].second << std::endl;
        if (curr_idx != max_size-1)
            g_n_return = g_n_1_return + (1 - discount_factor_) * history_[curr_idx + n_steps-1].second * pow(discount_factor_, n_steps-1) -(1 - discount_factor_) * pow(discount_factor_, n_steps-1) * v_table_[history_[curr_idx + n_steps-1].first];
        else {
            g_n_return = history_[curr_idx + n_steps-1].second;
        }

    } else {
         std::cout<<"history"<< std::endl;
        g_n_return = g_n_1_return;
    }

    // std::cout << "Computed " << n_steps << "-step return: " << g_n_return << std::endl;
}

void TDLambdaAgent::run(double& reward, const std::pair<int,int>& current_pos){
    // get start position
    encode_state(current_pos, current_state_);
    if(previous_state_ != -1){
        // Store the (state, reward) pair in history
        history_.emplace_back(static_cast<unsigned int>(current_state_), reward);
        // std::cout << "Added to history: State x:=" << current_state_ % static_cast<int>(params_->grid_width()) << " and y:=" << current_state_ / static_cast<int>(params_->grid_width()) << " with reward " << reward << std::endl;
    }
    select_action(current_pos);
    previous_state_ = current_state_;
    previous_action_ = action_;
} 


void TDLambdaAgent::save_q_table() {
    std::ofstream file(filename_, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file for saving Q-table: " << filename_ << std::endl;
        return;
    }

    size_t rows = v_table_.size();
    size_t cols = v_table_.empty() ? 0 : 1;

    // Write dimensions (optional header line)
    file << rows << " " << cols << "\n";

    // Write V-values row by row
    for (size_t i = 0; i < v_table_.size(); ++i) {
        file << i << " " << v_table_[i] << "\n"; // new line for each state
    }

    file.close();
    std::cout << "V-table saved to text file: " << filename_ << std::endl;
}

void TDLambdaAgent::load_v_table() {
    std::ifstream file(filename_, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "No existing V-table found (" << filename_ << "), starting fresh." << std::endl;
        initialize_v_table();
        return;
    }

    size_t rows, cols;
    file >> rows >> cols;

    if (!file.good() || rows == 0 || cols == 0) {
        std::cerr << "Invalid V-table format in file: " << filename_ << std::endl;
        initialize_v_table();
        return;
    }

    v_table_.resize(rows, 0.0); 

    for (size_t i = 0; i < v_table_.size(); ++i) { 
        if (!(file >> v_table_[i])) {
            std::cerr << "Error reading V-table at index " << i << std::endl;
            initialize_v_table();
            file.close();
            return;
        }
    }

    file.close();
    std::cout << "V-table loaded from text file: " << filename_ << std::endl;
}


