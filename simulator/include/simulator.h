// This is a simulator of the gridbot which can move on a 2D grid
// The goal is to reach a target position while avoiding walls
// The simulator will provide feedback on the bot's position and status

#include <math.h>
#include <vector>
#include <stdexcept>
#include <iostream>
#include <memory>
#include "utilities.h"
#include "parameters.h" 


#ifndef SIMULATOR_H
#define SIMULATOR_H


class GridCell{
    public:
        GridCell(const int x,const int y, const bool is_wall){
            x_ = x;
            y_ = y;
            is_wall_ = is_wall;
        }

        ~GridCell()=default;

        bool is_wall() const { return is_wall_; }

    private:
        int x_;
        int y_;
        bool is_wall_ = false;
};

class Grid{
    public:
        Grid() = default;

        Grid(const int width,const int height,const std::vector<std::pair<int,int>>& walls){
            width_ = width;
            height_ = height;
            cells_.resize(height, std::vector<GridCell>(width, GridCell(0,0,false)));

            for(int y=0; y<height; y++){
                for(int x=0; x<width; x++){                    
                    cells_[y][x] = GridCell(x, y, false);
                    if(x==0 || x==width-1 || y==0 || y==height-1){
                        cells_[y][x] = GridCell(x, y, true);
                        std::cout << "Added wall at (" << x << ", " << y << ")" << std::endl;
                    }
                }
                
            }

            for(const auto& wall:walls){
                int wx = wall.first;
                int wy = wall.second;
                if(wx>=0 && wx<width && wy>=0 && wy<height){
                    cells_[wy][wx] = GridCell(wx, wy, true);
                } else {
                    throw std::out_of_range("Wall position out of grid bounds");
                }
            }
        }

        ~Grid()=default;

        bool is_cell_wall(int x, int y) const {
            return cells_[y][x].is_wall();
        }

    private:
        int width_;
        int height_;
        std::vector<std::vector<GridCell>> cells_;
};


class Simulator{
    public:
        Simulator();
        ~Simulator() = default;

        void play(const Action& action, double& reward, bool& reached_goal);
        
        static std::shared_ptr<Simulator> get_instance(); 
        
        void get_bot_position(std::pair<int,int>& pos) const { pos = bot_pos_; }

        void reset() ;

    private:
        static std::shared_ptr<Simulator> simulator_;
        std::shared_ptr<Parameters> params_;
        Grid grid_;
        std::pair<int,int> bot_pos_;
        std::pair<int,int> target_pos_;
        void compute_reward(double& reward, const bool hit_wall);

};

#endif
