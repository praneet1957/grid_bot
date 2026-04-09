#ifndef GRIDBOT_H
#define GRIDBOT_H

#include "algorithm.h"
#include "simulator.h"
#include "utilities.h"
#include "parameters.h"
#include "visualiser.h"
#include <memory>
#include <thread>
#include <chrono>

class GridBot{
    public:
        GridBot();

        ~GridBot()=default;

        void run();

        void stop();

        bool is_running() const {return flg_run_;}

        static std::shared_ptr<GridBot> get_instance();
        
    private:
        std::shared_ptr<TDLambdaAgent> algorithm_;
        std::shared_ptr<Simulator> simulator_;
        std::shared_ptr<Parameters> params_;
        std::shared_ptr<Visualiser> visualiser_;
        static std::shared_ptr<GridBot> gridbot_;

        std::thread th_gridbot_;
        std::atomic<bool> flg_run_ = true;
        int iteration_ = 0;
        int epoch_ = 0;
        std::pair<int,int> bot_pos_;

        void reset();
};


#endif