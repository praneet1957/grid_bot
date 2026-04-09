#include "gridbot.h"
#include <memory>
#include <thread>
#include <chrono>
#include <signal.h>
#include <iostream>
#include <atomic>

std::atomic<bool> flg_run{false};

void signal_handler(int signal){
    // Handle signals if necessary
    if (signal == SIGINT || signal == SIGTERM) {
        std::cout << "Signal " << signal << " received, stopping GridBot..." << std::endl;
        flg_run = false;
    }
}

int main(int argc, char** argv){

    signal(SIGINT, signal_handler);  
    signal(SIGTERM, signal_handler); 

    std::shared_ptr<GridBot> gridbot = GridBot::get_instance();
    std::cout << "GridBot has instance." << std::endl;

    // The gridbot runs in its own thread
    // Main thread can be used for other tasks, e.g., monitoring, user input, etc.
    // std::this_thread::sleep_for(std::chrono::seconds(1)); // Let it run 10 seconds
    flg_run = true;
    std::cout << "GridBot has started." << std::endl;

    try{
        while (flg_run){
            // Main thread can perform other tasks here
            std::this_thread::sleep_for(std::chrono::milliseconds(10));

            if (!gridbot->is_running()){
                gridbot->stop();
                flg_run=false; // Exit if the gridbot has stopped running
            }
        }

        gridbot->stop(); // Ensure the gridbot is stopped before exiting
        std::cout << "GridBot has been stopped. Exiting main." << std::endl;

       
    } catch (const std::exception& e) {
        std::cerr << "Exception in main loop: " << e.what() << std::endl;
    } catch (...) {
        std::cerr << "Unknown exception in main loop." << std::endl;
    }
    return 0;
}