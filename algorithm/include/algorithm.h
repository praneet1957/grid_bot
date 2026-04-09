#ifndef ALGORITHM_H
#define ALGORITHM_H

#include "utilities.h"
#include "parameters.h"
#include <vector>
#include <fstream>


enum class AlgorithmType {
    Q_LEARNING,
    SARSA,
    DQN,
    POLICY_GRADIENT
};

class Algorithm{
    public:
        Algorithm()=default;
        virtual ~Algorithm()=default;

        virtual void run(double& reward, const std::pair<int,int>& current_pos) = 0;
        virtual void reset() = 0;
        virtual void get_action(Action& action) const = 0;

    protected:
        std::shared_ptr<Parameters> params_;
        int state_size_;
        
};

class QLearningAgent : public Algorithm{
   public:
    QLearningAgent();
     
    ~QLearningAgent()=default;

    void run(double& reward,  const std::pair<int,int>& current_pos) override;

    void get_action(Action& action) const { action = action_; }

    static std::shared_ptr<QLearningAgent> get_instance();

    void reset();

    void save_q_table();

    void load_q_table();


   protected:
    static std::shared_ptr<QLearningAgent> q_learning_agent_;
    double learning_rate_;
    double discount_factor_;
    double exploration_rate_;
    std::vector<std::vector<double>> q_table_;
    bool flg_run_ = true;
    Action action_ , previous_action_;
    int current_state_, previous_state_ =-1;
    std::string q_table_file_ = "q_table.txt";

    void initialize_q_table();

    virtual void update_q_value(int prev_state, Action& prev_action, double& reward);

    virtual void select_action(int state);

    void encode_state(const std::pair<int,int>& state, int& encoded_state);

};


class SARSAAgent : public QLearningAgent{
   public:
    SARSAAgent();
     
    ~SARSAAgent()=default;

    static std::shared_ptr<SARSAAgent> get_instance();

    bool backward_trace_ = false;

   private:
    static std::shared_ptr<SARSAAgent> sarsa_agent_;

    void update_q_value(int prev_state, Action& prev_action, double& reward) override;

    void run(double& reward, const std::pair<int,int>& current_pos) override;

};


// class DQNAgent{



// };



// class PolicyGradientAgent{



// };


// class ActorCriticAgent{



// };


class TDLambdaAgent : public Algorithm{
    public:
        TDLambdaAgent();
        ~TDLambdaAgent()=default;

        static std::shared_ptr<TDLambdaAgent> get_instance();

        void get_action(Action& action) const { action = action_; }

        void reset();

        void save_q_table();

        void load_v_table();

        void run(double& reward, const std::pair<int,int>& current_pos) override;


    private:
        static std::shared_ptr<TDLambdaAgent> value_iteration_agent_ ;
        double learning_rate_;
        double discount_factor_;
        double exploration_rate_;
        double lambda_return_;
        std::vector< double> v_table_;
        bool flg_run_ = true;
        Action action_ , previous_action_;
        int current_state_, previous_state_ = -1;
        std::string filename_ = "v_table.txt";
        std::vector<std::pair<unsigned int, double>> history_; // stores state and reward history

        void initialize_v_table();

        virtual void update_v_value(unsigned int state, double reward, int index);

        virtual void select_action(const std::pair<int,int>& state);

        void encode_state(const std::pair<int,int>& state, int& encoded_state);
 
        void compute_lambda_returns(int curr_idx, double& lambda_return);

        void compute_n_returns(int curr_idx, int n_steps, double& g_n_return, double& g_n_1_return);

        void train_on_history();
};



#endif