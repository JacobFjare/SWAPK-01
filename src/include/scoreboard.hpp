#pragma once
#include <ncurses.h>
#include <vector>
#include <concepts>
enum  class playerCount {SinglePlayer, Multiplayer};
const int minLevel = 1;
class Scoreboard
{
    public:
        Scoreboard(int count)
        :Count(count),score(count,0)
        {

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
            }else if constexpr(std::is_same_v<T, std::string> )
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
        void add_point(int p)
        {
         score[p] += 1;   
        }
        void update_score(int row)
        {
            for(int i = 0; i < Count; i++)
            {
                print_out_scores(row+i, "P", i + 1, "Score, ", score[i]);
               // print(row + i, "P", i + 1, "Score", score[i]);
            }
        }

    private:
        struct PlayerInfo {
            std::string Name;
            int score;
            int PlayerID;
        };
       int Count = 0;
       std::vector<int> score = {};
};