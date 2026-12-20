#pragma once
#include <ncurses.h>
#include <string>
#include <type_traits>
#include <vector>
#include <concepts>
#include "Player.hpp"
#include "FruitUDL.hpp"
enum  class playerCount {SinglePlayer, Multiplayer};
const int minLevel = 1;
class Scoreboard
{
    public:
        explicit Scoreboard(const std::vector<std::string>& names)
        :Count(static_cast<int>(names.size()))
        {
            score.reserve(Count);
            for(int i = 0; i < Count; i++)
            {
                score.push_back(Player::PlayerInfo{names[i], 0, i + 1});
            }
        }
        template< typename... Args>
        void print_out_scores(int row, Args&&... args)
        {
            move(row,2);
            (print(args),...);
        }
        template<typename T>
        void print(const T& v)
        {
            if constexpr(std::is_integral_v<T>)
            {
                printw("%d ", static_cast<int>(v));
            }else if constexpr(std::is_integral_v<std::decay_t<T>>)
            {
                //print out for UDL 
                printw("%d ",static_cast<int>(v));
            }
            else if constexpr(std::is_same_v<T, std::string> )
            {
                printw("%s ", v.c_str());
            }else if constexpr(std::is_convertible_v<const T&, const char*>)
            {
                printw("%s ", static_cast<const char*>(v));
            }
            else 
            {
                printw("NONE"); //maybe delete. depending on input
            }
        }
        void add_point(int p, int point)
        {
         //score[p] += 1;
         
         for(auto &player : score)
         {
            if(player.PlayerID == p)
            {
               //++player.score;
               player.score += point;
               return;
            }
         }
        }
        void add_point(int p, fruitUDL point)
        {
            add_point(p, points.val);
        }
        void update_score(int row)
        {
            for(int i = 0; i < Count; i++)
            {
                print_out_scores(row + i, "Player:", score[i].Name,
                                 "ID:", score[i].PlayerID,
                                 "Score:", score[i].score);
               // print(row + i, "P", i + 1, "Score", score[i]);
            }
            //perhaps refresh here or not. dont know yet
            refresh();
        }

    private:
    
       int Count = 0;
       std::vector<Player::PlayerInfo> score = {};
};