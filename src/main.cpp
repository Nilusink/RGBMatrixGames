#include <array>

#include "games/controller.hpp"
#include "games/basegame.hpp"
#include "games/display.hpp"
#include "games/flappy.hpp"
#include "games/snake.hpp"
#include "games/menu.hpp"
#include "panel_config.h"



matrix::Matrix mat;


bool in_menu = true;


controller::Controller c(JOY_X, JOY_Y, JOY_SW);

snake::Snake sn(mat, c);
flappy::Flappy fl(mat, c);


std::array<base::BaseGame *, 2> games = {&sn, &fl};


menu::Menu men(mat, games);


void setup(){
    // setup serial for debugging
    Serial.begin(115200);

    // setup matrix
    mat.setup();
    mat.display->setPanelBrightness(30); // SETS THE BRIGHTNESS HERE. 60 OR LOWER IDEAL.
}


double now, last = millis();
void loop()
{
    now = (double)millis() / 1000;

    // game finished
    if (!men.getGame().step(now - last) || in_menu)
    {
        men.getGame().render();
        men.getGame().game_over_screen();

        // wait for user to click continue
        delay(500);
        uint8_t buttons = c.getButtons();
        while (!buttons)
        {
            delay(10);
            buttons = c.getButtons();
        }

        // go into menu
        bool in_settings = false;
        if (buttons & JOY_DEPRESS)
        {
            in_menu = true;
            men.reset();

            while (in_menu)
            {
                buttons = c.getButtons();

                if (in_settings)
                {
                    if (buttons & JOY_ARROWS)
                    {
                        if (!men.settingsPage(buttons))
                        {
                            in_settings = false;
                            men.reset();
                        }

                        delay(200);
                    }
                }
                else
                {
                    if (buttons & JOY_ARROWS)
                    {
                        if (buttons & JOY_LEFT)
                            men.prevPage();
                        
                        else if (buttons & JOY_RIGHT)
                            men.nextPage();
                        
                        else if (buttons & JOY_UP)
                            in_menu = false;
                        
                        else if (buttons & JOY_DOWN)
                            in_settings = true;
                        
                        delay(200);
                    }
                }
            }
        }

        // reset game status
        men.getGame().reset();
        now = (double)millis() / 1000;
    }

    men.getGame().render();

    last = now;
}
