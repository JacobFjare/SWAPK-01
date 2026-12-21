#include "include/Key.hpp"
#include "include/Draw.hpp"
#include "include/Game.hpp"
#include "include/Snake.hpp"
#include "include/scoreboard.hpp"
#include "include/Fruit.hpp"
#include <boost/signals2.hpp>
#include "config.hpp"
#include "iostream"
#include <string>
#include <vector>
struct AliveStatus
{
    using result_type = bool;

    template<typename itinput>
    bool operator()(itinput first, itinput last) const
    {
        for(auto it = first; it != last; ++it)
        {
            if(*it)
            {
                return true;
            }
        }
        return false;
    }
};
int main()
{
    //boost stuff
    boost::signals2::signal<bool(), AliveStatus> GameAlive;
   
    // init key
    Key<int, 1> key;

    // init screen
    initscr(); /* starts curses mode */
    noecho();
    curs_set(0);

    // Init drawer
    Draw<20, 20> drawer(20);

    // Init snake
    std::deque<Point> snakeBody;      // because deque has push_front()
    snakeBody.push_back(Point{5, 5}); // head
    snakeBody.push_back(Point{4, 5});
    snakeBody.push_back(Point{3, 5}); // tail
    Snake snake(snakeBody);

    // Init fruit
    // Draw::Point fruit_point{10, 8};
    struct Fruit fruit;
    fruit.pos_x = 10;
    fruit.pos_y = 10;

    //get the names from the build.sh
    std::vector<std::string> scoreboardNames;
    for (int i = 0; i < playerCount; i++)
    {
        // build sh playerNames gets extracted here
        scoreboardNames.emplace_back(::playerNames[i]);
    }
    //score board
    Scoreboard board(scoreboardNames);
    // Init and start the game
<<<<<<< HEAD
    //uses height from build script
    key<int,1> key;
    Key<int,2> key2;
    struct Fruit fruit2;
    fruit2.pos_x = 10;
    fruit2.pos_y = 10;
    Snake snake2(snakeBody);
    Draw<20, 20> drawer2(26);

    Game<width,height,playerCount> game(snake, &fruit, drawer, key, board, height + 3, 1);
    Game<width,height,playerCount> game2(snake2, &fruit2, drawer2, key2, board, height + 3, 2);
    
    //boost signal connection
    GameAlive.connect([&game]() { return game.game_alive(); });
    GameAlive.connect([&game2]() { return game2.game_alive(); });

=======
    //uses height from build script)
    //testing...
    
    Game game(snake, &fruit, drawer, key, board, height + 3, 1);
>>>>>>> feature/draw-multi
    game.init_map();
    game2.init_map();
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);
    while(1)
    {
        KEYPOS m;
        if(game.game_alive())
        {
            m = key.KeySTM();
            game.run(m);
        }
        if(game2.game_alive())
        {
            m = key2.KeySTM();
            game2.run(m);
        }
    }
    //game.run();
};